// Swaps two components of an EnTT storage: plain fields and a small vector.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1405AF7A0
{
    char aData[0x100];
};
void sub_00000001405B0880(Element_1405AF7A0* pElement);   // 0x00000001405B0880

struct Item_1404C5340
{
    char unk0x00[0x50];
    Element_1405AF7A0* pElements;   // 0x50
    unsigned long long nElements;   // 0x58
    long long nCapacity;            // 0x60, negative when the storage is not owned
    char aInline[0x190 - 0x68];     // 0x68

    Item_1404C5340(Item_1404C5340&& other) noexcept;   // 0x00000001405B0B20
    __forceinline ~Item_1404C5340()
    {
        for (Element_1405AF7A0 *p = pElements, *pEnd = pElements + nElements; p != pEnd; ++p)
            sub_00000001405B0880(p);
        if (nCapacity >= 0)
        {
            void* p = pElements;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Value_1405B0BE0;
void sub_00000001405B0BE0(Value_1405B0BE0* pLeft, Value_1405B0BE0* pRight);   // 0x00000001405B0BE0

struct Pool_1404C5340
{
    char unk0x00[0x38];
    Item_1404C5340* pElements;                // 0x38
};

// 0x00000001404C5340
void sub_00000001404C5340(Pool_1404C5340* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_1404C5340& tA = pPool->pElements[nIndexA];
    Item_1404C5340& tB = pPool->pElements[nIndexB];
    Item_1404C5340 tTmp(static_cast<Item_1404C5340&&>(tA));
    sub_00000001405B0BE0(reinterpret_cast<Value_1405B0BE0*>(&tA), reinterpret_cast<Value_1405B0BE0*>(&tB));
    sub_00000001405B0BE0(reinterpret_cast<Value_1405B0BE0*>(&tB), reinterpret_cast<Value_1405B0BE0*>(&tTmp));
}
