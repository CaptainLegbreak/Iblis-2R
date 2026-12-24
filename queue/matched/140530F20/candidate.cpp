// Swaps two components of an EnTT storage: a name, a value, a flag and an owned object.
// Not original, two devices for what LTCG knew: noalias on the string functions (they touch nothing but their strings), and
// volatile where the temporary is read or cleared although nothing can see it (the string's storage in the destructor,
// the owned pointer after the move).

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

    __declspec(noalias) String_14007A040(String_14007A040&& other) noexcept;   // 0x000000014025D300
    __declspec(noalias) void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline ~String_14007A040()
    {
        if (nCapacity >= 0)
        {
            void* p = *static_cast<void* volatile*>(&pData);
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
    void* p;

    __forceinline Owned_140530F20(Owned_140530F20&& other) : p(other.p) { other.p = 0; }
    __forceinline Owned_140530F20& operator=(Owned_140530F20&& other)
    {
        if (p)
            ((Resource_1408DD330*)p)->Release();
        p = other.p;
        *static_cast<void* volatile*>(&other.p) = 0;
        return *this;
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
    __forceinline Item_140530F20& operator=(Item_140530F20&& other)
    {
        tName.MoveFrom(other.tName);
        fValue = other.fValue;
        bFlag = other.bFlag;
        tOwned = static_cast<Owned_140530F20&&>(other.tOwned);
        return *this;
    }
};

struct Pool_140530F20
{
    char unk0x00[0x38];
    Item_140530F20* pElements;                // 0x38
};

// 0x0000000140530F20
void sub_0000000140530F20(Pool_140530F20* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_140530F20& tA = pPool->pElements[nIndexA];
    Item_140530F20& tB = pPool->pElements[nIndexB];
    Item_140530F20 tTmp(static_cast<Item_140530F20&&>(tA));
    sub_0000000140533D10(reinterpret_cast<Object_0000000140533D10*>(&tA), reinterpret_cast<Object_0000000140533D10*>(&tB));
    tB = static_cast<Item_140530F20&&>(tTmp);
}
