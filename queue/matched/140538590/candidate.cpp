struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14061F0F0;
void sub_00000001406201D0(Element_14061F0F0* pElement);   // 0x00000001406201D0

// A 0x100-byte element with an out-of-line destructor.
struct Item406201D0_140538590
{
    unsigned char abBytes[0x100];

    ~Item406201D0_140538590()
    {
        sub_00000001406201D0((Element_14061F0F0*)this);
    }
};

// An array: destroys its items, then frees the storage unless the capacity is negative (borrowed storage), and forgets
// the pointer.
struct ItemArray406201D0_140538590
{
    Item406201D0_140538590* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~ItemArray406201D0_140538590()
    {
        for (Item406201D0_140538590* pItem = pData, *pEnd = pData + nSize; pItem != pEnd; ++pItem)
        {
            pItem->~Item406201D0_140538590();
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
struct Element_140538590
{
    char aPad00[0x50];
    ItemArray406201D0_140538590 tItems50;   // 0x50
    char aPad68[0x128];
};

// Destroys every element in [pFirst, pLast).
// 0x0000000140538590
void sub_0000000140538590(Element_140538590* pFirst, Element_140538590* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140538590();
    }
}
