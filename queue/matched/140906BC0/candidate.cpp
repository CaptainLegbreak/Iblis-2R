struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_98D5A0;
void sub_000000014091A9E0(Owner_98D5A0* pData);   // 0x000000014091A9E0

// An owning pointer: destroys what it points at, if anything.
struct Item4098D5A0_1409071A0
{
    void* pObject;

    ~Item4098D5A0_1409071A0()
    {
        if (pObject)
        {
            sub_000000014091A9E0((Owner_98D5A0*)pObject);
        }
    }
};

// An array: destroys its items, then frees the storage unless the capacity is negative (borrowed storage), and forgets
// the pointer.
struct ItemArray4098D5A0_1409071A0
{
    Item4098D5A0_1409071A0* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~ItemArray4098D5A0_1409071A0()
    {
        for (Item4098D5A0_1409071A0* pItem = pData, *pEnd = pData + nSize; pItem != pEnd; ++pItem)
        {
            pItem->~Item4098D5A0_1409071A0();
        }
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// One element.
struct Element_1409071A0
{
    char aPad00[0x8];
    ItemArray4098D5A0_1409071A0 tItems08;   // 0x8
};

void sub_00000001409071A0(Element_1409071A0* pFirst, Element_1409071A0* pLast);   // 0x00000001409071A0

struct Array_00000001409070C0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};
void* sub_00000001409070C0(Array_00000001409070C0* pThis, unsigned long long nRequired);   // 0x00000001409070C0
void sub_0000000140907240(Element_1409071A0* pFirst, Element_1409071A0* pLast, void* pDest);   // 0x0000000140907240

struct Allocator_0000000140906BC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

// Reserves room for nRequired elements: moves the elements into a larger block, destroys the old ones, frees the old
// block unless it is borrowed, and marks the new one as owned.
// 0x0000000140906BC0
void sub_0000000140906BC0(Array_00000001409070C0* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        void* pNew = sub_00000001409070C0(pThis, nRequired);
        Element_1409071A0* pFirst = static_cast<Element_1409071A0*>(pThis->pData);
        sub_0000000140907240(pFirst, pFirst + pThis->nCount, pNew);
        pFirst = static_cast<Element_1409071A0*>(pThis->pData);
        sub_00000001409071A0(pFirst, pFirst + pThis->nCount);
        if (!pThis->bFlag && pThis->pData)
            reinterpret_cast<Allocator_0000000140906BC0*>(&g_0000000141C1DCD0)->Free(pThis->pData);
        pThis->pData = pNew;
        pThis->bFlag = 0;
    }
}
