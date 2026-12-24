struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0xA0];             // 0x18

    String_14007A040(String_14007A040&& other) noexcept;   // 0x000000014025D300
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline ~String_14007A040()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Object_0000000140533D10;
Object_0000000140533D10* sub_0000000140533D10(Object_0000000140533D10* pThis, Object_0000000140533D10* pOther);   // 0x0000000140533D10
struct Resource_1408DD330
{
    void Release();   // 0x00000001408DD330
};

struct Owned_140530F20
{
    Resource_1408DD330* p;

    __forceinline Owned_140530F20(Owned_140530F20&& other) : p(other.p) { other.p = 0; }
    __forceinline ~Owned_140530F20()
    {
        if (p)
            p->Release();
    }
};

struct Item_140530F20
{
    String_14007A040 tName;         // 0x00
    float fValue;                   // 0xB8
    bool bFlag;                     // 0xBC
    Owned_140530F20 tOwned;         // 0xC0

    __forceinline Item_140530F20(Item_140530F20&& other)
        : tName(static_cast<String_14007A040&&>(other.tName)), fValue(other.fValue), bFlag(other.bFlag),
          tOwned(static_cast<Owned_140530F20&&>(other.tOwned))
    {
    }
};

struct Pool_140530E00
{
    char unk0x00[0x38];
    Item_140530F20* pBegin;         // 0x38
    Item_140530F20* pEnd;           // 0x40
};

// Removes a component of an EnTT storage by moving the last one into its place and dropping the last.
// 0x0000000140530E00
void sub_0000000140530E00(Pool_140530E00* pPool, unsigned long long nIndex)
{
    Item_140530F20 tLast(static_cast<Item_140530F20&&>(pPool->pEnd[-1]));
    sub_0000000140533D10(reinterpret_cast<Object_0000000140533D10*>(&pPool->pBegin[nIndex]), reinterpret_cast<Object_0000000140533D10*>(&tLast));
    pPool->pEnd[-1].~Item_140530F20();
    --pPool->pEnd;
}
