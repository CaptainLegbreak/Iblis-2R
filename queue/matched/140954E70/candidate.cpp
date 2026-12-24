inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Pair_140954E70
{
    void* pFirst;
    void* pSecond;

    Pair_140954E70() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Array_1407A5400
{
    Pair_140954E70* pData;              // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nCapacity;             // 0x0C
};
bool sub_00000001407A5400(Array_1407A5400* pArray, unsigned int nCount);   // 0x00000001407A5400

// Grows or shrinks the array to nCount items, constructing empty items when it grows; false when the storage cannot
// grow.
// 0x0000000140954E70
bool sub_0000000140954E70(Array_1407A5400* pArray, unsigned int nNewCount)
{
    unsigned int nSize = pArray->nCount;
    if (nNewCount > nSize)
    {
        if (pArray->nCapacity == 0)
        {
            if (!sub_00000001407A5400(pArray, nNewCount))
                return false;
        }
        else if (nNewCount > pArray->nCapacity)
        {
            unsigned int nNew = nNewCount == 0 ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nNew < nNewCount)
                return false;
            if (!sub_00000001407A5400(pArray, nNew))
                return false;
        }
        Pair_140954E70* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nSize - nNewCount); i < 0; ++i)
            new (&pEnd[i]) Pair_140954E70();
    }
    pArray->nCount = nNewCount;
    return true;
}
