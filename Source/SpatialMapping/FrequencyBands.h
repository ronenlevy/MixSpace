#pragma once

namespace FrequencyBands
{
    enum class Band
    {
        LowBass = 1,
        Bass,
        LowMid,
        Mid,
        HighMid,
        Presence,
        Air
    };

    inline int getBandForFrequency (float frequency)
    {
        if (frequency >= 40.0f && frequency < 100.0f)   return 1;
        if (frequency >= 100.0f && frequency < 200.0f)  return 2;
        if (frequency >= 200.0f && frequency < 800.0f)  return 3;
        if (frequency >= 800.0f && frequency < 2000.0f) return 4;
        if (frequency >= 2000.0f && frequency < 5000.0f) return 5;
        if (frequency >= 5000.0f && frequency < 10000.0f) return 6;
        if (frequency >= 10000.0f && frequency <= 18000.0f) return 7;

        return 0; // מחוץ לטווח
    }
}