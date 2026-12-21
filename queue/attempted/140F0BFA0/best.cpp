typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Array_140816520
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

// A 16-byte entry owning a block freed through the free hook.
struct Entry_140F0BFA0
{
    void* pBlock;                           // 0x00
    void* pUnk08;                           // 0x08
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Resizes the entry array to nSize: freed entries release their blocks, new entries start empty. Fails when the
// storage cannot grow.
// 0x0000000140F0BFA0
bool sub_0000000140F0BFA0(Array_140816520* pArray, unsigned int nSize)
{
    unsigned int nOld = pArray->nSize;
    if (nSize < nOld)
    {
        long long nDelta = (int)(nSize - nOld);
        if (nDelta < 0)
        {
            Entry_140F0BFA0* pEntry = (Entry_140F0BFA0*)pArray->pData + (nOld + nDelta);
            for (long long nLeft = -nDelta; nLeft; --nLeft, ++pEntry)
            {
            if (pEntry->pBlock)
            {
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pEntry->pBlock, 0);
                else
                    sub_00000001407E3030(pEntry->pBlock, 0);
                pEntry->pBlock = nullptr;
            }
            }
        }
    }
    else if (nSize > nOld)
    {
        unsigned int nCapacity = pArray->nCapacity;
        if (!nCapacity)
        {
            if (!sub_0000000140816520(pArray, nSize))
                return false;
        }
        else if (nSize > nCapacity)
        {
            unsigned int nGrow;
            if (!nSize)
                nGrow = 8;
            else
            {
                nGrow = nSize + 8 + (nSize >> 1);
                if (nGrow < nSize)
                    return false;
            }
            if (!sub_0000000140816520(pArray, nGrow))
                return false;
        }
        long long nDelta = (int)(nOld - nSize);
        if (nDelta < 0)
        {
            Entry_140F0BFA0* pEntry = (Entry_140F0BFA0*)pArray->pData + (nSize + nDelta);
            for (long long nLeft = -nDelta; nLeft; --nLeft, ++pEntry)
            {
            if (pEntry)
            {
                pEntry->pBlock = nullptr;
                pEntry->pUnk08 = nullptr;
            }
            }
        }
    }
    pArray->nSize = nSize;
    return true;
}
