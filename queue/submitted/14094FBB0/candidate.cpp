struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Block_14094FBB0
{
    float aValues[12];
};

// A 64-byte element: an int, then a 48-byte block at 0x10.
struct Item_14094FBB0
{
    int nKey;                               // 0x00
    char pad04[0xC];
    Block_14094FBB0 tBlock;                 // 0x10

    Item_14094FBB0& operator=(const Item_14094FBB0& tOther)
    {
        nKey = tOther.nKey;
        tBlock = tOther.tBlock;
        return *this;
    }
};

struct Array_14053E0A0
{
    Item_14094FBB0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bBorrowed : 1;           // set while pData is storage the array does not own
};

void* sub_000000014053E0A0(Array_14053E0A0* pThis, unsigned long long nRequired);   // 0x000000014053E0A0

// Makes room for at least nRequired 64-byte elements: moves them to a bigger owned block and frees the old one
// when the array owned it.
// 0x000000014094FBB0
void sub_000000014094FBB0(Array_14053E0A0* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        Item_14094FBB0* pNew = (Item_14094FBB0*)sub_000000014053E0A0(pThis, nRequired);
        Item_14094FBB0* pDest = pNew;
        Item_14094FBB0* pEnd = pThis->pData + pThis->nCount;
        for (Item_14094FBB0* pSrc = pThis->pData; pSrc != pEnd; ++pSrc, ++pDest)
            *pDest = *pSrc;
        if (!pThis->bBorrowed)
        {
            Item_14094FBB0* pOld = pThis->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pThis->bBorrowed = 0;
        pThis->pData = pNew;
    }
}
