struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_98D5A0;
void sub_000000014098D5A0(Owner_98D5A0* pData);   // 0x000000014098D5A0

// An owning pointer: destroys what it points at, if anything.
struct Item4098D5A0_140979B70
{
    void* pObject;

    ~Item4098D5A0_140979B70()
    {
        if (pObject)
        {
            sub_000000014098D5A0((Owner_98D5A0*)pObject);
        }
    }
};

// An array: destroys its items, then frees the storage unless the capacity is negative (borrowed storage), and forgets
// the pointer.
struct ItemArray4098D5A0_140979B70
{
    Item4098D5A0_140979B70* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~ItemArray4098D5A0_140979B70()
    {
        for (Item4098D5A0_140979B70* pItem = pData, *pEnd = pData + nSize; pItem != pEnd; ++pItem)
        {
            pItem->~Item4098D5A0_140979B70();
        }
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// One element.
struct Element_140979B70
{
    char aPad00[0x8];
    ItemArray4098D5A0_140979B70 tItems08;   // 0x8
};

void sub_0000000140979B70(Element_140979B70* pFirst, Element_140979B70* pLast);   // 0x0000000140979B70

struct Array_0000000140979A90
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void* sub_0000000140979A90(Array_0000000140979A90* pThis, unsigned long long nRequired);   // 0x0000000140979A90
void sub_0000000140979C80(Element_140979B70* pFirst, Element_140979B70* pLast, void* pDest);   // 0x0000000140979C80

struct Allocator_0000000140979590
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

// Reserves room for nRequired elements: moves the elements into a larger block, destroys the old ones, frees the old
// block unless it is borrowed, and marks the new one as owned.
// 0x0000000140979590
void sub_0000000140979590(Array_0000000140979A90* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        void* pNew = sub_0000000140979A90(pThis, nRequired);
        Element_140979B70* pFirst = static_cast<Element_140979B70*>(pThis->pData);
        sub_0000000140979C80(pFirst, pFirst + pThis->nCount, pNew);
        pFirst = static_cast<Element_140979B70*>(pThis->pData);
        sub_0000000140979B70(pFirst, pFirst + pThis->nCount);
        if (!pThis->bFlag && pThis->pData)
            reinterpret_cast<Allocator_0000000140979590*>(&g_0000000141D0CEA0)->Free(pThis->pData);
        pThis->pData = pNew;
        pThis->bFlag = 0;
    }
}
