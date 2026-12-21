// 0x00000001409F3C70  builds a view over a source record: zeroes the view, copies the record's six leading values,
// points at five of its later fields, copies four flag bytes (or, in the alternate mode, the three alternates into
// the last three) and records the mode, then installs the view's function table.

struct Funcs_1409F3C70
{
    void* pfnFirst;                     // 0x00
    void* pfnSecond;                    // 0x08
};

extern const Funcs_1409F3C70 g_0000000141660620;   // 0x0000000141660620

struct Source_1409F3C70
{
    unsigned long long anValues[6];     // 0x00
    unsigned int nField30;              // 0x30
    unsigned int nField34;              // 0x34
    unsigned long long nField38;        // 0x38
    unsigned long long nField40;        // 0x40
    unsigned long long nField48;        // 0x48
    char aUnk50[0x08];
    unsigned char abFlags[4];           // 0x58
    unsigned char abAlternate[3];       // 0x5C
};

struct View_1409F3C70
{
    unsigned long long anValues[6];     // 0x00
    const unsigned int* pField30;       // 0x30
    const unsigned int* pField34;       // 0x38
    const unsigned long long* pField38; // 0x40
    const unsigned long long* pField40; // 0x48
    const unsigned long long* pField48; // 0x50
    unsigned char abFlags[4];           // 0x58
    bool bAlternate;                    // 0x5C
    char aUnk5D[0x03];
    Funcs_1409F3C70 tFuncs;             // 0x60
};

// 0x00000001409F3C70
void sub_00000001409F3C70(View_1409F3C70* pThis, const Source_1409F3C70* pSource, bool bAlternate)
{
    const unsigned int* pField30 = &pSource->nField30;
    const unsigned int* pField34 = &pSource->nField34;
    const unsigned long long* pField38 = &pSource->nField38;
    const unsigned long long* pField40 = &pSource->nField40;
    const unsigned long long* pField48 = &pSource->nField48;
    *pThis = View_1409F3C70();
    for (int i = 0; i < 6; ++i)
        pThis->anValues[i] = pSource->anValues[i];
    pThis->pField30 = pField30;
    pThis->pField34 = pField34;
    pThis->pField38 = pField38;
    pThis->pField40 = pField40;
    pThis->pField48 = pField48;
    if (bAlternate)
    {
        pThis->abFlags[1] = pSource->abAlternate[0];
        pThis->abFlags[2] = pSource->abAlternate[1];
        pThis->abFlags[3] = pSource->abAlternate[2];
    }
    else
    {
        pThis->abFlags[0] = pSource->abFlags[0];
        pThis->abFlags[1] = pSource->abFlags[1];
        pThis->abFlags[2] = pSource->abFlags[2];
        pThis->abFlags[3] = pSource->abFlags[3];
    }
    pThis->bAlternate = bAlternate;
    pThis->tFuncs = g_0000000141660620;
}
