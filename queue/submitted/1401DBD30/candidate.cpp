// A width and a height.
struct Size_1401DBD30
{
    int nWidth;             // 0x00
    int nHeight;            // 0x04

    Size_1401DBD30& operator=(const Size_1401DBD30& tOther)
    {
        nWidth = tOther.nWidth;
        nHeight = tOther.nHeight;
        return *this;
    }
};

__forceinline Size_1401DBD30 operator*(const Size_1401DBD30& a, const Size_1401DBD30& b)
{
    Size_1401DBD30 tResult = { a.nWidth * b.nWidth, a.nHeight * b.nHeight };
    return tResult;
}

struct Layout_1401DBD30
{
    char pad0[0x78];
    Size_1401DBD30 tSize;   // 0x78
    char pad80[0x459 - 0x80];
    bool bDirty;            // 0x459
    char pad45A[0x580 - 0x45A];
    void* pSource;          // 0x580
    void* pTarget;          // 0x588
    char pad590[0x5A8 - 0x590];
    char tView[0x10];       // 0x5A8
    Size_1401DBD30 tScale;  // 0x5B8
    char pad5C0[0x628 - 0x5C0];
    Size_1401DBD30 tCells;  // 0x628
};

void sub_00000001405F42B0(void* a, void* b, void* c);   // 0x00000001405F42B0

// Works out the size in pixels from the cells and the scale, clears the dirty mark, and hands the source on when there is a target.
// 0x00000001401DBD30
void sub_00000001401DBD30(Layout_1401DBD30* pLayout)
{
    pLayout->tSize = pLayout->tCells * pLayout->tScale;
    // non-original: a loop that runs once and does nothing; it keeps the size's stores ahead of the test below
    for (int nOnce = 1; nOnce; --nOnce) {}
    pLayout->bDirty = false;
    if (pLayout->pTarget)
        sub_00000001405F42B0(pLayout->tView, pLayout->pSource, nullptr);
}
