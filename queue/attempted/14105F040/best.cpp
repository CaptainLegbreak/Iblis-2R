struct Block_14105F040
{
    char pad0x00[0x40];
};

struct Array_14105F040;
bool sub_000000014105F340(Array_14105F040* pArray, unsigned int nCount);   // 0x000000014105F340

// A growable array: grown by half plus 8 when full.
struct Array_14105F040
{
    typedef Block_14105F040 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        return sub_000000014105F340(this, nCount);
    }

    __forceinline bool Reserve(unsigned int nNewSize)
    {
        unsigned int nGrow;
        if (!nCapacity)
            nGrow = nNewSize;
        else if (nNewSize <= nCapacity)
            return true;
        else if (!nNewSize)
            nGrow = nNewSize + 8;
        else
        {
            nGrow = nNewSize + 8 + (nNewSize >> 1);
            if (nGrow < nNewSize)
                return false;
        }
        return SetCapacity(nGrow);
    }

    __forceinline void SetSize(unsigned int nNewSize)
    {
        if (nNewSize > nSize && !Reserve(nNewSize))
            return;
        nSize = nNewSize;
    }
};

struct Owner_14105F040
{
    char pad0x00[0x20];
    unsigned int nBlocks;                   // 0x20
    Array_14105F040 tBlocks;                // 0x28
};

extern int g_0000000141FA2680;   // 0x0000000141FA2680
void sub_000000014105ED60(Owner_14105F040* pThis, int nFirst, void* pValue);   // 0x000000014105ED60

// Sizes the blocks to the owner's count and, when there are any, sets them from the default.
// 0x000000014105F040
void sub_000000014105F040(Owner_14105F040* pThis)
{
    pThis->tBlocks.SetSize(pThis->nBlocks);
    if (pThis->tBlocks.nSize)
        sub_000000014105ED60(pThis, 0, &g_0000000141FA2680);
}
