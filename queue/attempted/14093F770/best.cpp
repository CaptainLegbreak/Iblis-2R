struct Array_1407EA450
{
    void** pData;                           // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407EA450(Array_1407EA450* pArray, unsigned int nCount);   // 0x00000001407EA450

extern int g_0000000141D38140;   // 0x0000000141D38140

struct Handle_14093F770
{
    int nValue;
    Handle_14093F770(int n) : nValue(n) {}
};

inline bool Grow_14093F770(Array_1407EA450* pArray, unsigned int nCount)
{
    if (pArray->nCapacity == 0)
        return sub_00000001407EA450(pArray, nCount);
    if (nCount <= pArray->nCapacity)
        return true;
    unsigned int nNewCapacity = nCount == 0 ? 8 : nCount + 8 + nCount / 2;
    if (nNewCapacity < nCount)
        return false;
    return sub_00000001407EA450(pArray, nNewCapacity);
}

inline bool Resize_14093F770(Array_1407EA450* pArray, unsigned int nCount)
{
    unsigned int nOldSize = pArray->nSize;
    if (nCount <= nOldSize)
        return true;
    if (!Grow_14093F770(pArray, nCount))
        return false;
    pArray->nSize = nCount;
    for (unsigned int i = nOldSize; i < pArray->nSize; ++i)
        pArray->pData[i] = nullptr;
    return true;
}

struct Pool_14093F770
{
    int nNext;                              // 0x00
    char unk0x04[0x04];
    Array_1407EA450 tSlots;                 // 0x08

    Handle_14093F770 sub_000000014093F770();
};

// Hands out the next handle, growing the slot array (new slots empty) to cover it; the invalid handle when the
// array cannot grow.
// 0x000000014093F770
Handle_14093F770 Pool_14093F770::sub_000000014093F770()
{
    if (!Resize_14093F770(&tSlots, nNext + 1))
        return Handle_14093F770(g_0000000141D38140);
    int nIndex = nNext;
    nNext = nIndex + 1;
    return Handle_14093F770(nIndex);
}
