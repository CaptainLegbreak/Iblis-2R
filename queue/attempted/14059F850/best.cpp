// Swaps two components of an EnTT storage: a name, a value, a flag and an owned object.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0xA0];             // 0x18

    String_140088E90(String_140088E90&& other) noexcept;   // 0x00000001402A5050
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    __forceinline ~String_140088E90()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Object_00000001405A2640;
Object_00000001405A2640* sub_00000001405A2640(Object_00000001405A2640* pThis, Object_00000001405A2640* pOther);   // 0x00000001405A2640
void sub_000000014094EC60(void* pOwned);   // 0x000000014094EC60

struct Owned_14059F850
{
    void* p;

    __forceinline Owned_14059F850(Owned_14059F850&& other) : p(other.p) { other.p = 0; }
    __forceinline Owned_14059F850& operator=(Owned_14059F850&& other)
    {
        if (p)
            sub_000000014094EC60(p);
        p = other.p;
        other.p = 0;
        return *this;
    }
};

struct Item_14059F850
{
    String_140088E90 tName;         // 0x00
    float fValue;                   // 0xB8
    bool bFlag;                     // 0xBC
    Owned_14059F850 tOwned;         // 0xC0

    __forceinline Item_14059F850(Item_14059F850&& other)
        : tName(static_cast<String_140088E90&&>(other.tName)), fValue(other.fValue), bFlag(other.bFlag),
          tOwned(static_cast<Owned_14059F850&&>(other.tOwned))
    {
    }
    __forceinline Item_14059F850& operator=(Item_14059F850&& other)
    {
        tName.MoveFrom(other.tName);
        fValue = other.fValue;
        bFlag = other.bFlag;
        tOwned = static_cast<Owned_14059F850&&>(other.tOwned);
        return *this;
    }
};

struct Pool_14059F850
{
    char unk0x00[0x38];
    Item_14059F850* pElements;                // 0x38
};

// 0x000000014059F850
void sub_000000014059F850(Pool_14059F850* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_14059F850& tA = pPool->pElements[nIndexA];
    Item_14059F850& tB = pPool->pElements[nIndexB];
    Item_14059F850 tTmp(static_cast<Item_14059F850&&>(tA));
    sub_00000001405A2640(reinterpret_cast<Object_00000001405A2640*>(&tA), reinterpret_cast<Object_00000001405A2640*>(&tB));
    tB = static_cast<Item_14059F850&&>(tTmp);
}
