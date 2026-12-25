// Sets the pair array's count. Growing reserves room first (half again plus 8 once it has storage) and constructs
// the new pairs in place; shrinking only lowers the count. Returns false when the room can't be had.
#include <iso646.h>
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

struct Entry_14077ED80
{
    unsigned char a[0x18];
};

struct TripleArray_14077ED80
{
    Entry_14077ED80* pData;    // 0x00
    char aUnknown08[0x04];
    unsigned int nCount;        // 0x0C
};
bool sub_000000014077ED80(TripleArray_14077ED80* pArray, unsigned int nCount);   // 0x000000014077ED80

struct Half_0000000140944430
{
    unsigned char a[0x0C];
};

struct Pair_0000000140944430
{
    Half_0000000140944430 aHalves[2];   // 0x00
};

struct PairArray_0000000140944430
{
    Pair_0000000140944430* pData;       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
};

// 0x0000000140944430
bool sub_0000000140944430(PairArray_0000000140944430* pThis, unsigned int nCount)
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
        if (!sub_000000014077ED80(reinterpret_cast<TripleArray_14077ED80*>(pThis), nGrow))
            return false;
    construct:
        int nDiff = (int)(nSize - nCount);
        Pair_0000000140944430* pData = pThis->pData;
if ((int)(long long)pThis) { for (int nOnce = 1; nOnce < 2; ++nOnce) { } }
        if (nDiff < 0)
        {
            Pair_0000000140944430* pPair = pData + nCount + nDiff;
            for (int i = nDiff; i; ++i, ++pPair)
            {
                if (pPair)
                {
                    for (int j = 0; j < 2; ++j)
                        sub_00000001402DCFB0(&pPair->aHalves[j]);
                }
            }
        }
    }
    pThis->nSize = nCount;
    return true;
}

