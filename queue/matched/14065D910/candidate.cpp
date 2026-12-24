void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0
extern int g_0000000141999C34;   // 0x0000000141999C34
extern float g_0000000141D2763C;   // 0x0000000141D2763C

// Sets the gamma level (0 keeps the current one), logs it, and maps the clamped 0-255 level to a 1.2-3.2 gamma value.
// 0x000000014065D910
void sub_000000014065D910(int nGamma)
{
    int nLevel = g_0000000141999C34;
    if (nGamma != 0)
        nLevel = nGamma;
    g_0000000141999C34 = nLevel;
    sub_000000014009F9C0("Setting gamma to %d", nLevel);
    if (nLevel < 0)
        nLevel = 0;
    else if (nLevel > 255)
        nLevel = 255;
    float fLevel = (float)nLevel / 255.0f;
    g_0000000141D2763C = (1.0f - fLevel) * 1.2f + fLevel * 3.2f;
}
