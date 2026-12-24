struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Block_1408DE280
{
    float aValues[12];
};

// A 64-byte element: an int, then a 48-byte block at 0x10.
struct Item_1408DE280
{
    int nKey;                               // 0x00
    char pad04[0xC];
    Block_1408DE280 tBlock;                 // 0x10

    Item_1408DE280& operator=(const Item_1408DE280& tOther)
    {
        nKey = tOther.nKey;
        tBlock = tOther.tBlock;
        return *this;
    }
};

struct Array_1404CF800
{
    Item_1408DE280* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bBorrowed : 1;           // set while pData is storage the array does not own
};

void* sub_00000001404CF800(Array_1404CF800* pThis, unsigned long long nRequired);   // 0x00000001404CF800

// Makes room for at least nRequired 64-byte elements: moves them to a bigger owned block and frees the old one
// when the array owned it.
// 0x00000001408DE280
void sub_00000001408DE280(Array_1404CF800* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        Item_1408DE280* pNew = (Item_1408DE280*)sub_00000001404CF800(pThis, nRequired);
        Item_1408DE280* pDest = pNew;
        Item_1408DE280* pEnd = pThis->pData + pThis->nCount;
        for (Item_1408DE280* pSrc = pThis->pData; pSrc != pEnd; ++pSrc, ++pDest)
            *pDest = *pSrc;
        if (!pThis->bBorrowed)
        {
            Item_1408DE280* pOld = pThis->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pThis->bBorrowed = 0;
        pThis->pData = pNew;
    }
}
