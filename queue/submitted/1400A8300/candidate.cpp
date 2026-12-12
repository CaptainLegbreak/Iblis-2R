struct Global_00000001400A8300
{
    char pad0[0x6724];
    float fScale;
    char pad6728[0xEED8 - 0x6728];
    int nWidth;
    int nHeight;
};
Global_00000001400A8300* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the global state object; the void() declaration ignores the result
void sub_000000014087AEF0(Global_00000001400A8300* pGlobal, int nWidth, int nHeight);   // 0x000000014087AEF0

// 0x00000001400A8300
void sub_00000001400A8300(void* pUnused, const int* pValue)
{
    int nValue = *pValue;
    Global_00000001400A8300* pGlobal = sub_000000014085BA30();
    pGlobal->fScale = (float)nValue / 100.0f;
    sub_000000014087AEF0(pGlobal, pGlobal->nWidth, pGlobal->nHeight);
}
