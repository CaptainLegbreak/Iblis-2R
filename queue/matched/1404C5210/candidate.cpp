// Removes the element at an index by moving the last element into its place and dropping the last one.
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

struct Owner_1404C5210
{
    char unk0x00[0x38];
    Item_1404C5340* pBegin;                 // 0x38
    Item_1404C5340* pEnd;                   // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x00000001404C5210
void Owner_1404C5210::RemoveAt(unsigned long long nIndex)
{
    Item_1404C5340 tLast(static_cast<Item_1404C5340&&>(pEnd[-1]));
    sub_00000001405B0BE0(reinterpret_cast<Value_1405B0BE0*>(&pBegin[nIndex]), reinterpret_cast<Value_1405B0BE0*>(&tLast));
    Item_1404C5340& tBack = pEnd[-1];
    for (Element_1405AF7A0 *p = tBack.pElements, *pStop = tBack.pElements + tBack.nElements; p != pStop; ++p)
        sub_00000001405B0880(p);
    if (tBack.nCapacity >= 0)
    {
        void* p = tBack.pElements;
        sub_0000000140B3AC60()->Free(p);
        tBack.pElements = nullptr;
    }
    --pEnd;
}
