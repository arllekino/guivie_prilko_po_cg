#pragma once
#include <string>
#include "../../Utils/miniaudio.h"

class AudioManager
{
public:
    AudioManager()
    {
        ma_engine_init(nullptr, &m_engine);
    }

    ~AudioManager()
    {
        ma_engine_uninit(&m_engine);
    }

    void PlaySound(const std::string& filepath)
    {
        ma_engine_play_sound(&m_engine, filepath.c_str(), nullptr);
    }

private:
    ma_engine m_engine{};
};