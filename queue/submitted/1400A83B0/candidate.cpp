void sub_00000001400B07D0(const char* szFormat, ...);   // 0x00000001400B07D0

extern float g_0000000141E168C0;   // 0x0000000141E168C0

// 0x00000001400A83B0
void sub_00000001400A83B0(void* pContext, int* pValue)
{
    int nContrast = *pValue;
    sub_00000001400B07D0("Setting contrast to: %i", nContrast);
    float fRatio = (float)nContrast / 100.0f;
    g_0000000141E168C0 = (1.0f - fRatio) * 0.75f + fRatio * 1.25f;
}
