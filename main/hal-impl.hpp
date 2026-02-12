#pragma once

#include "hal-iface.hpp"
#include "board/m5stack/tab5.hpp"

class HalImpl : public Hal<HalImpl>
{
    wrapper::M5StackTab5& board_ = wrapper::M5StackTab5::GetInstance();
public:
    bool BoardInitImpl();
    bool BoardDeinitImpl();
    bool BoardResetImpl();
    bool BoardCheckImpl();
    void DelayImpl(uint32_t ms);
    uint32_t GetTickImpl();
    bool DisplayOnImpl();
    bool DisplayOffImpl();
    bool DisplaySetBrightnessImpl(uint8_t brightness);
    bool DisplayGetBrightnessImpl(uint8_t &brightness);
};
