# How the simulator works

## Layers

```
gui (views)  ->  viewmodel  ->  service  ->  model
```

| Layer | Directory | Responsibility |
|---|---|---|
| Model | `src/model` | `math/`, `scene/` (points, rods, presets, scene builders), `view/` (camera, picking, axis grid steps, editor parameters), and the physics: `dynamics/` (integration, drag pull, energy and momentum, physical parameters), `stepping/` (stepper, substeps, step halving, step start, limits, time parameters), `constraints/` (rod and contact constraints, solver), `collision/` (spatial hash, contact pair search, contact distances). Knows nothing about the application, time or the mouse. |
| Services | `src/service` | Application logic that connects the model: settings, the simulation clock, the session (Start/Pause/Stop), scene editing and dragging. |
| ViewModels | `src/viewmodel` | State and commands for each view: what to show, what a click means, the active tool, the selection and the camera. `state/` holds the editor state shared by several views (selection, tool), `canvas/` and `panels/` mirror the views in `gui/`. |
| Views | `src/gui` | Dear ImGui only. Each view reads its ViewModel and forwards user actions to it. Views do not use services and take only plain values (`Vec2`, `Bounds`, parameter structs) from the model. |
| Adapters | `src/lib` | Window, GLFW and ImGui setup. |

`main.cpp` creates the services, the root `AppViewModel` and the root `AppView`.

## One rendered frame

1. `AppViewModel::update` asks the session to advance by the frame time, passing the drag target if a point is being dragged.
2. `SimulationSession` does nothing unless it is running. Otherwise `SimulationClock` turns the frame time into fixed ticks:
   - the frame time is capped at 0.1 s and multiplied by the speed multiplier,
   - a tick lasts `1 / TPS` seconds; leftover time waits for the next frame,
   - ticks run until they are all done or 12 ms of real time have passed; whatever is left is dropped, so an overloaded simulation slows down instead of freezing the program.
3. For every tick the `Stepper` advances the scene.
4. The views draw the scene through their ViewModels.

## One tick (`model/stepping`, `model/dynamics`)

1. The tick is split into substeps so that no point travels more than half a contact distance in one substep (at most 32 substeps). The estimate includes the velocity of the points and the pull of a dragged point.
2. Each substep is a step:
   1. The position of every point at the start of the step is remembered (`StepStart`).
   2. A dragged movable point gets the pull of a critically damped spring towards the drag target, integrated implicitly so that it is stable at any TPS.
   3. Movable points get half of the gravity kick, air resistance (`v *= exp(-k * dt)`) and move by `v * dt`. Fixed points stay where they are, except a dragged fixed point, which is moved towards the target.
   4. `ContactPairs` finds, with a spatial hash, the pairs of points and point–rod pairs that may touch in this step.
   5. The position solver runs (see below).
   6. Velocities are taken from how far each point moved, plus the second half of the gravity kick. If the position solver did not converge, the correction is not real motion, so movable points keep their previous velocity instead.
   7. The velocity solver runs (see below).
3. A step whose position solver did not converge is redone as two half steps, as long as the half step lowers the error (at most 4 levels, so a step is split into at most 16 parts). Whichever result has the lower error is kept; the halves count with the worse of their two errors.

## Constraints (`model/constraints`)

Each rod and each contact pair becomes a constraint object for the step (`RodConstraint`, `PointPointContact`, `PointRodContact`), with one method for positions and one for velocities. `ConstraintSolver` corrects them in turn (Gauss–Seidel) until the error is small enough or the pass limit is reached.

All numeric limits (passes, tolerances, substeps, halvings, pull rate) are in `PhysicsLimits`, set in `data/params`.

| Constraint | Positions | Velocities |
|---|---|---|
| Rod length | SHAKE: the rod is corrected along its direction from the start of the step, which keeps the energy. If the rod turned by more than 60° in one step, it is corrected along its current direction instead. | RATTLE: the relative velocity along the rod is removed. |
| Point vs point (distance 2 × radius) | Overlapping points are pushed apart. | The approaching velocity of touching points is removed, so collisions are fully inelastic. |
| Point vs rod (distance radius + half the rod width) | The point and the rod are pushed apart; the rod's share is split between its ends by how close the contact is to each. | The approaching velocity is removed. |

- Positions are done when every rod is within 0.3 % of its length and every overlap within 0.3 % of the contact distance.
- Velocities are done when no constraint is broken by more than 0.003 m/s.
- Two elements count as touching when they are within the position tolerance of the contact distance.
- A correction is split between two points by inverse mass, so a fixed point never moves and the lighter point moves more.
- There is no friction and no restitution.

## Editing rules (`service/scene_editing`)

- While the simulation is stopped or paused, moving a point changes the length of its rods to fit. While it runs, rods keep their length.
- Changing the mass or the fixed flag of a point does not change any rod.
- A rod is never shorter than a point's diameter plus `EPSILON` (`Rod::MIN_LENGTH`), so the points it joins never overlap. A mass is never smaller than `EPSILON`.
- The point radius (0.08 m, `Point::RADIUS`) and the rod width (0.03 m, `Rod::WIDTH`) are fixed.

## Session rules (`service/session`)

- Start remembers the scene; Stop brings it back. Element ids are never handed out twice, so an element added while running cannot take the id of one that existed before Start.
- Loading a preset or clearing the scene replaces it and increases the scene version. The selection, the hovered element, the rod being drawn and a drag all belong to one scene version and are dropped when it changes.

## Dragging (`service/drag`)

- The dragged point follows the cursor at the offset it was grabbed with, in every state.
- Stopped or paused: the point is moved directly and its rods fit (editing rule above).
- Running: the stepper pulls the point towards the same target (spring for movable points, direct motion for fixed points).
