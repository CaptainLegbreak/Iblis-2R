struct Global_0000000140097750
{
    char pad0[0x6724];
    float fScale;
    char pad6728[0xEED8 - 0x6728];
    int nWidth;
    int nHeight;
};
Global_0000000140097750* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the global state object; the void() declaration ignores the result
void sub_0000000140809D10(Global_0000000140097750* pGlobal, int nWidth, int nHeight);   // 0x0000000140809D10

// 0x0000000140097750
void sub_0000000140097750(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    Global_0000000140097750* pGlobal = sub_00000001407EA880();
    pGlobal->fScale = (float)nValue / 100.0f;
    sub_0000000140809D10(pGlobal, pGlobal->nWidth, pGlobal->nHeight);
}
