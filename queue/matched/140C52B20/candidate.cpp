#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_140C53180;
Item_140C53180* sub_0000000140C53180(Item_140C53180* pDest, Item_140C53180* pSrc);   // 0x0000000140C53180
// iblis: differs a move assignment: the place of the result there is the optional it assigns to

struct String_1408E7980
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[0x11];                     // 0x18

    String_1408E7980(String_1408E7980&& other);   // 0x00000001408E7980
    __forceinline ~String_1408E7980()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Optional_140C51DD0
{
    alignas(8) char aStorage[sizeof(String_1408E7980)];   // 0x00
    bool bSet;                              // 0x30

    __forceinline String_1408E7980& Value() { return *reinterpret_cast<String_1408E7980*>(aStorage); }
    __forceinline Optional_140C51DD0(Optional_140C51DD0&& t) : bSet(t.bSet)
    {
        if (bSet)
            new (aStorage) String_1408E7980(static_cast<String_1408E7980&&>(t.Value()));
    }
    __forceinline ~Optional_140C51DD0()
    {
        if (bSet)
            Value().~String_1408E7980();
    }
    __forceinline Optional_140C51DD0& operator=(Optional_140C51DD0&& t);
};
void sub_0000000140C51DD0(Optional_140C51DD0* pLeft, Optional_140C51DD0* pRight);   // 0x0000000140C51DD0

inline Optional_140C51DD0& Optional_140C51DD0::operator=(Optional_140C51DD0&& t)
{
    Optional_140C51DD0 tTemp(static_cast<Optional_140C51DD0&&>(t));
    sub_0000000140C51DD0(&tTemp, this);
    return *this;
}

// A plain value that may be missing.
template <class T> struct Optional_140C52B20
{
    T tValue;
    bool bSet;

    __forceinline Optional_140C52B20(const Optional_140C52B20& t) : bSet(t.bSet)
    {
        if (bSet)
            tValue = t.tValue;
    }
    __forceinline void Swap(Optional_140C52B20& t)
    {
        if (bSet && t.bSet)
        {
            const T tOld = tValue;
            tValue = t.tValue;
            t.tValue = tOld;
        }
        else if (bSet)
        {
            t.tValue = tValue;
            t.bSet = true;
            bSet = false;
        }
        else if (t.bSet)
        {
            tValue = t.tValue;
            bSet = true;
            t.bSet = false;
        }
    }
    __forceinline Optional_140C52B20& operator=(const Optional_140C52B20& t)
    {
        Optional_140C52B20 tTemp(t);
        tTemp.Swap(*this);
        return *this;
    }
};

struct Settings_140C52B20
{
    unsigned long long n00;                 // 0x000
    char t08[0x60];                         // 0x008
    char t68[0x60];                         // 0x068
    Optional_140C51DD0 tC8;                 // 0x0C8
    int n100;                               // 0x100
    Optional_140C52B20<int> t104;           // 0x104
    int n10C;                               // 0x10C
    int n110;                               // 0x110
    Optional_140C52B20<int> t114;           // 0x114
    Optional_140C52B20<int> t11C;           // 0x11C
    Optional_140C52B20<int> t124;           // 0x124
    Optional_140C52B20<int> t12C;           // 0x12C

    Settings_140C52B20& operator=(Settings_140C52B20&& t);
};

// 0x0000000140C52B20
Settings_140C52B20& Settings_140C52B20::operator=(Settings_140C52B20&& t)
{
    n00 = t.n00;
    sub_0000000140C53180((Item_140C53180*)t08, (Item_140C53180*)t.t08);
    sub_0000000140C53180((Item_140C53180*)t68, (Item_140C53180*)t.t68);
    tC8 = static_cast<Optional_140C51DD0&&>(t.tC8);
    n100 = t.n100;
    t104 = t.t104;
    n10C = t.n10C;
    n110 = t.n110;
    t114 = t.t114;
    t11C = t.t11C;
    t124 = t.t124;
    t12C = t.t12C;
    return *this;
}
