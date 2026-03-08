#pragma once
#include "Component.hpp"

class Focusable : public virtual Component
{
public:
    virtual ~Focusable() = default;

    virtual void onFocus() = 0;
    virtual void onBlur() = 0;
    virtual void onHover() {}
    virtual void onClick() {}
    bool isFocused() const { return focused; }

protected:
    bool focused = false;
};