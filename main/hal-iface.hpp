#pragma once

#include <cstdint>
#include <type_traits>
#include <utility>

template <typename Derived>
class Hal
{
    friend Derived;

protected:
    Hal() = default;
    ~Hal() = default;
    Hal(const Hal &) = delete;
    Hal &operator=(const Hal &) = delete;
    Hal(Hal &&) = delete;
    Hal &operator=(Hal &&) = delete;

    // BoardInit
    template <typename T>
    auto BoardInitHelper(int)
        -> decltype(std::declval<T>().BoardInitImpl(), bool())
    {
        return static_cast<Derived *>(this)->BoardInitImpl();
    }

    template <typename T>
    bool BoardInitHelper(long)
    {
        return false;
    }

    // BoardDeinit
    template <typename T>
    auto BoardDeinitHelper(int)
        -> decltype(std::declval<T>().BoardDeinitImpl(), bool())
    {
        return static_cast<Derived *>(this)->BoardDeinitImpl();
    }

    template <typename T>
    bool BoardDeinitHelper(long)
    {
        return false;
    }

    // BoardReset
    template <typename T>
    auto BoardResetHelper(int)
        -> decltype(std::declval<T>().BoardResetImpl(), bool())
    {
        return static_cast<Derived *>(this)->BoardResetImpl();
    }

    template <typename T>
    bool BoardResetHelper(long)
    {
        return false;
    }

    // BoardCheck
    template <typename T>
    auto BoardCheckHelper(int)
        -> decltype(std::declval<T>().BoardCheckImpl(), bool())
    {
        return static_cast<Derived *>(this)->BoardCheckImpl();
    }

    template <typename T>
    bool BoardCheckHelper(long)
    {
        return false;
    }

    // Delay
    template <typename T>
    auto DelayHelper(int, uint32_t ms)
        -> decltype(std::declval<T>().DelayImpl(ms), void())
    {
        static_cast<Derived *>(this)->DelayImpl(ms);
    }

    template <typename T>
    void DelayHelper(long, uint32_t ms)
    {
        // default do nothing
    }

    // GetTick
    template <typename T>
    auto GetTickHelper(int)
        -> decltype(std::declval<T>().GetTickImpl(), uint32_t())
    {
        return static_cast<Derived *>(this)->GetTickImpl();
    }

    template <typename T>
    uint32_t GetTickHelper(long)
    {
        return 0;
    }

    // DisplayOn
    template <typename T>
    auto DisplayOnHelper(int)
        -> decltype(std::declval<T>().DisplayOnImpl(), bool())
    {
        return static_cast<Derived *>(this)->DisplayOnImpl();
    }

    template <typename T>
    bool DisplayOnHelper(long)
    {
        return false;
    }

    // DisplayOff
    template <typename T>
    auto DisplayOffHelper(int)
        -> decltype(std::declval<T>().DisplayOffImpl(), bool())
    {
        return static_cast<Derived *>(this)->DisplayOffImpl();
    }

    template <typename T>
    bool DisplayOffHelper(long)
    {
        return false;
    }

    // DisplaySetBrightness
    template <typename T>
    auto DisplaySetBrightnessHelper(int, uint8_t brightness)
        -> decltype(std::declval<T>().DisplaySetBrightnessImpl(brightness), bool())
    {
        return static_cast<Derived *>(this)->DisplaySetBrightnessImpl(brightness);
    }

    template <typename T>
    bool DisplaySetBrightnessHelper(long, uint8_t brightness)
    {
        return false;
    }

    // DisplayGetBrightness
    template <typename T>
    auto DisplayGetBrightnessHelper(int, uint8_t &brightness)
        -> decltype(std::declval<T>().DisplayGetBrightnessImpl(brightness), bool())
    {
        return static_cast<Derived *>(this)->DisplayGetBrightnessImpl(brightness);
    }

    template <typename T>
    bool DisplayGetBrightnessHelper(long, uint8_t &brightness)
    {
        return false;
    }

public:
    static Derived &GetInstance()
    {
        static Derived instance;
        return instance;
    }

    bool BoardInit()
    {
        return BoardInitHelper<Derived>(0);
    }

    bool BoardDeinit()
    {
        return BoardDeinitHelper<Derived>(0);
    }

    bool BoardReset()
    {
        return BoardResetHelper<Derived>(0);
    }

    bool BoardCheck()
    {
        return BoardCheckHelper<Derived>(0);
    }

    void Delay(uint32_t ms)
    {
        DelayHelper<Derived>(0, ms);
    }

    uint32_t GetTick()
    {
        return GetTickHelper<Derived>(0);
    }

    // display
    bool DisplayOn()
    {
        return DisplayOnHelper<Derived>(0);
    }

    bool DisplayOff()
    {
        return DisplayOffHelper<Derived>(0);
    }

    bool DisplaySetBrightness(uint8_t brightness)
    {
        return DisplaySetBrightnessHelper<Derived>(0, brightness);
    }

    bool DisplayGetBrightness(uint8_t &brightness)
    {
        return DisplayGetBrightnessHelper<Derived>(0, brightness);
    }
};
