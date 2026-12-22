struct Block_1410E3310
{
    char pad0x00[0x40];
};

struct Array_1410E3310;
bool sub_00000001410E3610(Array_1410E3310* pArray, unsigned int nCount);   // 0x00000001410E3610

// A growable array: grown by half plus 8 when full.
struct Array_1410E3310
{
    typedef Block_1410E3310 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        return sub_00000001410E3610(this, nCount);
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

struct Owner_1410E3310
{
    char pad0x00[0x20];
    unsigned int nBlocks;                   // 0x20
    Array_1410E3310 tBlocks;                // 0x28
};

extern int g_0000000142091C90;   // 0x0000000142091C90
void sub_00000001410E3030(Owner_1410E3310* pThis, int nFirst, void* pValue);   // 0x00000001410E3030

// Sizes the blocks to the owner's count and, when there are any, sets them from the default.
// 0x00000001410E3310
void sub_00000001410E3310(Owner_1410E3310* pThis)
{
    pThis->tBlocks.SetSize(pThis->nBlocks);
    if (pThis->tBlocks.nSize)
        sub_00000001410E3030(pThis, 0, &g_0000000142091C90);
}
