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
void sub_000000014098D5A0(Owner_98D5A0*owner);   // 0x000000014098D5A0

// An owning pointer: destroys what it points at, if anything.
struct Item4098D5A0_140979B70
{
    void* pObject;

    ~Item4098D5A0_140979B70()
    {
        if (pObject)
        {
            sub_000000014098D5A0((Owner_98D5A0*)((void*)pObject));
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

// Destroys every element in [pFirst, pLast).
// 0x0000000140979B70
void sub_0000000140979B70(Element_140979B70* pFirst, Element_140979B70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140979B70();
    }
}
