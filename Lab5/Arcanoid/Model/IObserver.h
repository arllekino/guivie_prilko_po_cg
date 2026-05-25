#pragma once

template <typename T>
struct IObserver
{
    virtual void Notify(const T& state) = 0;
    virtual ~IObserver() = default;
};
