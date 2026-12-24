struct Array_140779330
{
    void** pData;                           // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140779330(Array_140779330* pArray, unsigned int nCount);   // 0x0000000140779330

extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Handle_1408CDF00
{
    int nValue;
    Handle_1408CDF00(int n) : nValue(n) {}
};

inline bool Grow_1408CDF00(Array_140779330* pArray, unsigned int nCount)
{
    if (pArray->nCapacity == 0)
        return sub_0000000140779330(pArray, nCount);
    if (nCount <= pArray->nCapacity)
        return true;
    unsigned int nNewCapacity = nCount == 0 ? 8 : nCount + 8 + nCount / 2;
    if (nNewCapacity < nCount)
        return false;
    return sub_0000000140779330(pArray, nNewCapacity);
}

inline bool Resize_1408CDF00(Array_140779330* pArray, unsigned int nCount)
{
    unsigned int nOldSize = pArray->nSize;
    if (nCount <= nOldSize)
        return true;
    if (!Grow_1408CDF00(pArray, nCount))
        return false;
    pArray->nSize = nCount;
    for (unsigned int i = nOldSize; i < pArray->nSize; ++i)
        pArray->pData[i] = nullptr;
    return true;
}

struct Pool_1408CDF00
{
    int nNext;                              // 0x00
    char unk0x04[0x04];
    Array_140779330 tSlots;                 // 0x08

    Handle_1408CDF00 sub_00000001408CDF00();
};

// Hands out the next handle, growing the slot array (new slots empty) to cover it; the invalid handle when the
// array cannot grow.
// 0x00000001408CDF00
Handle_1408CDF00 Pool_1408CDF00::sub_00000001408CDF00()
{
    if (!Resize_1408CDF00(&tSlots, nNext + 1))
        return Handle_1408CDF00(g_0000000141C48F60);
    int nIndex = nNext;
    nNext = nIndex + 1;
    return Handle_1408CDF00(nIndex);
}
