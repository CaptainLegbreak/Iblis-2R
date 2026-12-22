inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Array_1407EA450
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407EA450(Array_1407EA450*, unsigned int);   // 0x00000001407EA450
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppData, int nFrom, int nTo);   // 0x00000001407E6130

// Makes room for nCount elements: the first allocation is exact, later ones grow by half plus eight.
inline bool Reserve_1407E9AB0(Array_1407EA450* pArray, unsigned int nCount)
{
    if (!pArray->nCapacity)
        return sub_00000001407EA450(pArray, nCount);
    if (nCount > pArray->nCapacity)
    {
        unsigned int nGrow;
        if (!nCount)
            nGrow = 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        if (!sub_00000001407EA450(pArray, nGrow))
            return false;
    }
    return true;
}

// Resizes an array of 8-byte elements: destroys the ones past the new end, or grows and zeroes the added ones.
// 0x00000001407E9AB0
bool sub_00000001407E9AB0(Array_1407EA450* pArray, unsigned int nCount)
{
    unsigned int nOld = pArray->nSize;
    if (nCount < nOld)
    {
        sub_00000001407E6130((Counted_1407E6130**)pArray->pData, nCount, nOld);
    }
    else if (nCount > nOld)
    {
        if (!Reserve_1407E9AB0(pArray, nCount))
            return false;
        long long nDelta = (int)(nOld - nCount);
        unsigned long long* pEnd = (unsigned long long*)pArray->pData + nCount;
        for (; nDelta < 0; ++nDelta)
        {
            unsigned long long* pPlace = pEnd + nDelta;
            new (pPlace) unsigned long long(0);
        }
    }
    pArray->nSize = nCount;
    return true;
}
