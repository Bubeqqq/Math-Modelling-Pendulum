export module utils.pin;

export class PinObject {
protected:
    PinObject() = default;

public:
    virtual ~PinObject() = default;

    PinObject(const PinObject&) = delete;
    PinObject& operator=(const PinObject&) = delete;
    PinObject(PinObject&&) = delete;
    PinObject& operator=(PinObject&&) = delete;
};
