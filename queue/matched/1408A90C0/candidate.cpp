extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
// Move constructor: copies the header, moves a small vector of pointers with four inline slots (stealing the
// source's heap block, otherwise copying into the inline slots or an arena block), then copies the tail.
struct ArenaAllocator_1408A90C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Item_1408A90C0
{
    void* p;

    Item_1408A90C0(Item_1408A90C0&& other) : p(other.p) {}
};

struct MoveIterator_1408A90C0
{
    Item_1408A90C0* p;
    MoveIterator_1408A90C0(Item_1408A90C0* pItem) : p(pItem) {}
    Item_1408A90C0&& operator*() const { return (Item_1408A90C0&&)*p; }
    MoveIterator_1408A90C0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1408A90C0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1408A90C0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1408A90C0 tBegin, MoveIterator_1408A90C0 tEnd, Item_1408A90C0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Item_1408A90C0(*tBegin);
}

// A growable array with room for four items; the top bit of the capacity word marks storage it does not own.
struct Small_1408A90C0
{
    Item_1408A90C0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };
    void* aInline[4];                       // 0x18

    static Item_1408A90C0* Allocate(unsigned long long nCount)
    {
        unsigned long long nBytes = nCount * sizeof(Item_1408A90C0);
        if (!nBytes)
            return nullptr; if (nCount) { _ReadWriteBarrier(); } 
        return (Item_1408A90C0*)reinterpret_cast<ArenaAllocator_1408A90C0*>(&g_0000000141C1DCD0)->Allocate(nBytes, 8);
    }

    void AssignN(Item_1408A90C0* pItems, unsigned long long n) { Assign(MoveIterator_1408A90C0(pItems), MoveIterator_1408A90C0(pItems + n)); }
    void Assign(MoveIterator_1408A90C0&& tBegin, MoveIterator_1408A90C0&& tEnd)
    {
        long long nCount = tEnd - tBegin;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = Allocate(nCount);
            bNotOwned = 0;
            nCapacity = nCount;
        }
        CopyRange(tBegin, tEnd, pData);
        nSize = nCount;
    }

    Small_1408A90C0() : pData((Item_1408A90C0*)aInline), nSize(0), nCapacityWord(0x8000000000000004) {}
    Small_1408A90C0(Small_1408A90C0&& other){ nSize = 0; pData = (Item_1408A90C0*)aInline; nCapacityWord = 0x8000000000000004;
        Item_1408A90C0* pItems = other.pData;
        if (!other.bNotOwned)
        {
            bNotOwned = 0;
            pData = pItems;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = nullptr;
            other.nSize = 0;
            other.nCapacity = 0;
        }
        else
            Assign(MoveIterator_1408A90C0(pItems), MoveIterator_1408A90C0(other.pData + other.nSize));
    }
};

struct Bytes16_1408A90C0
{
    char a[16];
};

struct Bytes24_1408A90C0
{
    char a[24];
};
struct Words3_1408A90C0
{
    unsigned long long a[3];
};

struct Header_1408A90C0 { void* v; };
struct Object_1408A90C0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    bool b0C;                               // 0x0C
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    Bytes16_1408A90C0 t20;                  // 0x20
    Small_1408A90C0 tList;                  // 0x30
    Words3_1408A90C0 t68;                  // 0x68

    Object_1408A90C0(Object_1408A90C0&& tOther);
};

// 0x00000001408A90C0
Object_1408A90C0::Object_1408A90C0(Object_1408A90C0&& tOther)
    : p00(tOther.p00), n08(tOther.n08), b0C(tOther.b0C), p10(tOther.p10), n18(tOther.n18), t20(tOther.t20),
      tList(static_cast<Small_1408A90C0&&>(tOther.tList)), t68(tOther.t68)
{
}
