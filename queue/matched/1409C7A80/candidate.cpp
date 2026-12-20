inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pair_1409C7A80
{
    void* pFirst;
    void* pSecond;

    Pair_1409C7A80() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Array_140816520
{
    Pair_1409C7A80* pData;              // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nCapacity;             // 0x0C
};
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

// Grows or shrinks the array to nCount items, constructing empty items when it grows; false when the storage cannot
// grow.
// 0x00000001409C7A80
bool sub_00000001409C7A80(Array_140816520* pArray, unsigned int nNewCount)
{
    unsigned int nSize = pArray->nCount;
    if (nNewCount > nSize)
    {
        if (pArray->nCapacity == 0)
        {
            if (!sub_0000000140816520(pArray, nNewCount))
                return false;
        }
        else if (nNewCount > pArray->nCapacity)
        {
            unsigned int nNew = nNewCount == 0 ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nNew < nNewCount)
                return false;
            if (!sub_0000000140816520(pArray, nNew))
                return false;
        }
        Pair_1409C7A80* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nSize - nNewCount); i < 0; ++i)
            new (&pEnd[i]) Pair_1409C7A80();
    }
    pArray->nCount = nNewCount;
    return true;
}
