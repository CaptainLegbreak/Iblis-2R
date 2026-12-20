// Sets the pair array's count. Growing reserves room first (half again plus 8 once it has storage) and constructs
// the new pairs in place; shrinking only lowers the count. Returns false when the room can't be had.
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Entry_1407EFEA0
{
    unsigned char a[0x18];
};

struct TripleArray_1407EFEA0
{
    Entry_1407EFEA0* pData;    // 0x00
    char aUnknown08[0x04];
    unsigned int nCount;        // 0x0C
};
bool sub_00000001407EFEA0(TripleArray_1407EFEA0* pArray, unsigned int nCount);   // 0x00000001407EFEA0

struct Half_00000001409B7080
{
    unsigned char a[0x0C];
};

struct Pair_00000001409B7080
{
    Half_00000001409B7080 aHalves[2];   // 0x00
};

struct PairArray_00000001409B7080
{
    Pair_00000001409B7080* pData;       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
};

// 0x00000001409B7080
bool sub_00000001409B7080(PairArray_00000001409B7080* pThis, unsigned int nCount)
{
    unsigned int nSize = pThis->nSize;
    if (nCount > nSize)
    {
        unsigned int nCapacity = pThis->nCapacity;
        unsigned int nGrow;
        if (!nCapacity)
            nGrow = nCount;
        else if (nCount <= nCapacity)
            goto construct;
        else if (!nCount)
            nGrow = 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        if (!sub_00000001407EFEA0(reinterpret_cast<TripleArray_1407EFEA0*>(pThis), nGrow))
            return false;
    construct:
        int nDiff = (int)(nSize - nCount);
        Pair_00000001409B7080* pData = pThis->pData;
        if (nDiff < 0)
        {
            Pair_00000001409B7080* pPair = pData + nCount + nDiff;
            for (int i = nDiff; i; ++i, ++pPair)
            {
                if (pPair)
                {
                    for (int j = 0; j < 2; ++j)
                        sub_00000001403264A0(&pPair->aHalves[j]);
                }
            }
        }
    }
    pThis->nSize = nCount;
    return true;
}
