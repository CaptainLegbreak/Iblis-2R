void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0

extern float g_0000000141D27640;   // 0x0000000141D27640

// 0x0000000140097800
void sub_0000000140097800(void* pContext, int* pValue)
{
    int nContrast = *pValue;
    sub_000000014009F9C0("Setting contrast to: %i", nContrast);
    float fRatio = (float)nContrast / 100.0f;
    g_0000000141D27640 = (1.0f - fRatio) * 0.75f + fRatio * 1.25f;
}
