#include "hal-impl.hpp"
#include "wrapper/freertos.hpp"

bool HalImpl::BoardInitImpl()
{
    return board_.Init(10);
}

bool HalImpl::BoardDeinitImpl()
{
    return true;
}

bool HalImpl::BoardResetImpl()
{
    return true;
}

bool HalImpl::BoardCheckImpl()
{
    return true;
}

void HalImpl::DelayImpl(uint32_t ms)
{
    wrapper::Delay(ms);
}

uint32_t HalImpl::GetTickImpl()
{
    return 0;
}

bool HalImpl::DisplayOnImpl()
{
    board_.SetDisplayBacklight(true);
    return true;
}

bool HalImpl::DisplayOffImpl()
{
    board_.SetDisplayBacklight(false);
    return true;
}

bool HalImpl::DisplaySetBrightnessImpl(uint8_t brightness)
{
    board_.SetDisplayBrightness(brightness);
    return true;
}

bool HalImpl::DisplayGetBrightnessImpl(uint8_t &brightness)
{
    brightness = 0;
    return true;
}
