struct Layout_1401DBD30
{
    char pad0[0x78];
    int nWidth;             // 0x78
    int nHeight;            // 0x7C
    char pad80[0x459 - 0x80];
    bool bDirty;            // 0x459
    char pad45A[0x580 - 0x45A];
    void* pSource;          // 0x580
    void* pTarget;          // 0x588
    char pad590[0x5A8 - 0x590];
    char tView[0x10];       // 0x5A8
    int nScaleX;            // 0x5B8
    int nScaleY;            // 0x5BC
    char pad5C0[0x628 - 0x5C0];
    int nColumns;           // 0x628
    int nRows;              // 0x62C
};

void sub_00000001405F42B0(void* a, void* b, void* c);   // 0x00000001405F42B0

// 0x00000001401DBD30
void sub_00000001401DBD30(Layout_1401DBD30* pLayout)
{
    int nWidth = pLayout->nColumns * pLayout->nScaleX;
    int nHeight = pLayout->nRows * pLayout->nScaleY;
    pLayout->nWidth = nWidth;
    pLayout->nHeight = nHeight;
    pLayout->bDirty = false;
    if (pLayout->pTarget)
        sub_00000001405F42B0(pLayout->tView, pLayout->pSource, nullptr);
}
