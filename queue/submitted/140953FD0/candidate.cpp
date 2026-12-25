// A typed view of memory: a pointer, a size and a kind (0x40 a block of 64-byte rows, 0x10 a list of views, 0x18 a
// plain buffer).
struct View_140953FD0
{
    const void* pData;                      // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nKind;                     // 0x0C

    void Set(const void* pInData, unsigned int nInSize, unsigned int nInKind)
    {
        pData = pInData;
        nSize = nInSize;
        nKind = nInKind;
    }
};

struct ViewArray_140953FD0
{
    View_140953FD0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140954E70(ViewArray_140953FD0* pArray, unsigned int nNewCount);   // 0x0000000140954E70
// iblis: differs the same resize, over the views this unit names (16 bytes each, as the pairs in its definition)

struct Row_140953FD0
{
    char pad0[0x40];
};

struct Flags_140953FD0
{
    unsigned int nFlags;                    // 0x00
};

struct Output_140953FD0
{
    char pad0[0x10];
    View_140953FD0 tRows;                   // 0x10
};

struct Object_140953FD0
{
    char pad0[0x28];
    View_140953FD0 tBuffer;                 // 0x28
    char pad38[0x48 - 0x38];
    unsigned int nRowsSize;                 // 0x48
    char pad4C[0x70 - 0x4C];
    const void* pBufferData;                // 0x70
    unsigned int nBufferSize;               // 0x78
    char pad7C[0x1C0 - 0x7C];
    Row_140953FD0* pRows;                   // 0x1C0
    long long nRows;                        // 0x1C8
    long long nRowsCapacity;                // 0x1D0
    unsigned int* pPartSizes;               // 0x1D8
    unsigned int nParts;                    // 0x1E0
    char pad1E4[0x1E8 - 0x1E4];
    ViewArray_140953FD0 tPartViews;         // 0x1E8
    bool bSplit;                            // 0x1F8
};

bool sub_00000001409588D0(Object_140953FD0* pThis, void* pContext, Flags_140953FD0* pFlags);   // 0x00000001409588D0

static inline View_140953FD0 MakeView(const void* pData, unsigned int nSize, unsigned int nKind)
{
    // non-original: an empty loop that leaves no code, for the order in which the last view's size is read and its address stored.
    for (int nOnce = 1; nOnce < 2; ++nOnce)
    {
    }
    View_140953FD0 tView;
    tView.pData = pData;
    tView.nSize = nSize;
    tView.nKind = nKind;
    return tView;
}

// Fills pOutput: with the 0x200 flag, the row block goes in as one view or, when split, as one view per non-empty part
// (each part starting where the sizes before it end, counted in rows); then 0x1409588D0 and the buffer view.
// 0x0000000140953FD0
bool sub_0000000140953FD0(Object_140953FD0* pThis, void* pContext, void* pUnused, Output_140953FD0* pOutput,
                          Flags_140953FD0* pFlags)
{
    if (!pOutput)
        return false;
    if (pFlags->nFlags & 0x200)
    {
        if (!pThis->nRows)
            return false;
        ViewArray_140953FD0* pViews = &pThis->tPartViews;
        Row_140953FD0* pRows = pThis->pRows;
        if (pThis->bSplit)
        {
            if (!sub_0000000140954E70(pViews, pThis->nParts))
                return false;
            unsigned int nOffset = 0;
            for (unsigned int i = 0; i < pThis->nParts; ++i)
            {
                const unsigned int nSize = pThis->pPartSizes[i];
                if (nSize)
                {
                    pViews->pData[i] = MakeView(pRows + nOffset, nSize, 0x40);
                    nOffset += pThis->pPartSizes[i];
                }
            }
        }
        else
        {
            if (!sub_0000000140954E70(pViews, 1))
                return false;
            pViews->pData[0] = MakeView(pRows, pThis->nRowsSize, 0x40);
        }
        pOutput->tRows = MakeView(pViews->pData, pViews->nCount, 0x10);
    }
    if (!sub_00000001409588D0(pThis, pContext, pFlags))
        return false;
    pThis->tBuffer.Set(pThis->pBufferData, pThis->nBufferSize, 0x18);
    return true;
}
