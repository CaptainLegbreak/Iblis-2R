struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1405AF7A0;
void sub_00000001405B0880(Element_1405AF7A0* pElement);   // 0x00000001405B0880

// A 0x100-byte element with an out-of-line destructor.
struct Item406201D0_1404C9CF0
{
    unsigned char abBytes[0x100];

    ~Item406201D0_1404C9CF0()
    {
        sub_00000001405B0880((Element_1405AF7A0*)this);
    }
};

// An array: destroys its items, then frees the storage unless the capacity is negative (borrowed storage), and forgets
// the pointer.
struct ItemArray406201D0_1404C9CF0
{
    Item406201D0_1404C9CF0* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~ItemArray406201D0_1404C9CF0()
    {
        for (Item406201D0_1404C9CF0* pItem = pData, *pEnd = pData + nSize; pItem != pEnd; ++pItem)
        {
            pItem->~Item406201D0_1404C9CF0();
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
struct Element_1404C9CF0
{
    char aPad00[0x50];
    ItemArray406201D0_1404C9CF0 tItems50;   // 0x50
    char aPad68[0x128];
};

// Destroys every element in [pFirst, pLast).
// 0x00000001404C9CF0
void sub_00000001404C9CF0(Element_1404C9CF0* pFirst, Element_1404C9CF0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1404C9CF0();
    }
}
