void sub_00000001400B07D0(const char* szFormat, ...);   // 0x00000001400B07D0
extern int g_0000000141A88E0C;   // 0x0000000141A88E0C
extern float g_0000000141E168BC;   // 0x0000000141E168BC

// Sets the gamma level (0 keeps the current one), logs it, and maps the clamped 0-255 level to a 1.2-3.2 gamma value.
// 0x00000001406CD330
void sub_00000001406CD330(int nGamma)
{
    int nLevel = g_0000000141A88E0C;
    if (nGamma != 0)
        nLevel = nGamma;
    g_0000000141A88E0C = nLevel;
    sub_00000001400B07D0("Setting gamma to %d", nLevel);
    if (nLevel < 0)
        nLevel = 0;
    else if (nLevel > 255)
        nLevel = 255;
    float fLevel = (float)nLevel / 255.0f;
    g_0000000141E168BC = (1.0f - fLevel) * 1.2f + fLevel * 3.2f;
}
