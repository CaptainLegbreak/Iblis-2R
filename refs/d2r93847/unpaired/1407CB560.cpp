// Logs "Lightning strike event received from 2D game." on the "WeatherTranslation" channel (level 1) with its source position. Written from the disassembly.

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001407CB560
void sub_00000001407CB560()
{
    sub_000000014123B050_Log("WeatherTranslation", 1, "D2Prism\\src\\Translation\\weather_translation.cpp", 459, "Lightning strike event received from 2D game.");
}
