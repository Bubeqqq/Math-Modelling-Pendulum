module;

export module gui.state;

import utils.ints;

export struct MainWindowState final {
    float new_point_x = 200.0f;
    float new_point_y = 200.0f;
    uid connect_from_id = 0;
    uid connect_to_id = 0;
    bool add_point_on_click = false;
    bool dragging_point = false;
};
