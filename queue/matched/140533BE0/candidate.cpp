// Swaps two components of an EnTT storage: plain fields and a small vector.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14061F0F0
{
    char aData[0x100];
};
void sub_00000001406201D0(Element_14061F0F0* pElement);   // 0x00000001406201D0

struct Item_140533BE0
{
    char unk0x00[0x50];
    Element_14061F0F0* pElements;   // 0x50
    unsigned long long nElements;   // 0x58
    long long nCapacity;            // 0x60, negative when the storage is not owned
    char aInline[0x190 - 0x68];     // 0x68

    Item_140533BE0(Item_140533BE0&& other) noexcept;   // 0x0000000140620470
    __forceinline ~Item_140533BE0()
    {
        for (Element_14061F0F0 *p = pElements, *pEnd = pElements + nElements; p != pEnd; ++p)
            sub_00000001406201D0(p);
        if (nCapacity >= 0)
        {
            void* p = pElements;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Value_140620530;
void sub_0000000140620530(Value_140620530* pLeft, Value_140620530* pRight);   // 0x0000000140620530

struct Pool_140533BE0
{
    char unk0x00[0x38];
    Item_140533BE0* pElements;                // 0x38
};

// 0x0000000140533BE0
void sub_0000000140533BE0(Pool_140533BE0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_140533BE0& tA = pPool->pElements[nIndexA];
    Item_140533BE0& tB = pPool->pElements[nIndexB];
    Item_140533BE0 tTmp(static_cast<Item_140533BE0&&>(tA));
    sub_0000000140620530(reinterpret_cast<Value_140620530*>(&tA), reinterpret_cast<Value_140620530*>(&tB));
    sub_0000000140620530(reinterpret_cast<Value_140620530*>(&tB), reinterpret_cast<Value_140620530*>(&tTmp));
}
