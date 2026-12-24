// iblis: std:c++17
class RefCount_00000001407D5F40;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedPtr_1400869B0
{
    void* pObject;                             // 0x00
    RefCount_00000001407D5F40* pRep;           // 0x08
    void MoveFrom(SharedPtr_1400869B0& other)
    {
        pObject = other.pObject;
        pRep = other.pRep;
        other.pObject = 0;
        other.pRep = 0;
    }
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

#pragma pack(push, 4)
struct Entry_1401705E0
{
    SharedPtr_1400869B0 tShared;               // 0x00
    int n10;                                   // 0x10
    void* p14;                                 // 0x14
    struct { float x, y; } t1C;                // 0x1C
    int n24;                                   // 0x24
    int n28;                                   // 0x28
    int n2C;                                   // 0x2C
    int n30;                                   // 0x30

    void MoveFrom(Entry_1401705E0& other)
    {
        tShared.MoveFrom(other.tShared);
        n10 = other.n10;
        p14 = other.p14;
        t1C = other.t1C;
        n24 = other.n24;
        n28 = other.n28;
        n2C = other.n2C;
        n30 = other.n30;
    }
    __forceinline Entry_1401705E0& operator=(Entry_1401705E0&& other)
    {
        sub_00000001400869B0(&tShared, &other.tShared);
        n10 = other.n10;
        p14 = other.p14;
        t1C = other.t1C;
        n24 = other.n24;
        n28 = other.n28;
        n2C = other.n2C;
        n30 = other.n30;
        return *this;
    }
};
#pragma pack(pop)

// Destroys a range of entries, dropping each one's shared reference.
void sub_0000000140170560(Entry_1401705E0* pFirst, Entry_1401705E0* pLast);   // 0x0000000140170560
// iblis: differs the same 0x34-byte entry, under the name its move function gave it

namespace
{
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_1401705E0 { Entry_1401705E0* value; };
// Moves a range of entries into uninitialized storage and returns the end of the copies. Its body is here because the
// link knew which registers it leaves alone (r10).
// 0x00000001401705E0
__declspec(noinline) Entry_1401705E0* sub_00000001401705E0(Param0_1401705E0 pFirst_p, Entry_1401705E0* pLast, Entry_1401705E0* pDest)
{
    Entry_1401705E0* pFirst = pFirst_p.value;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        pDest->MoveFrom(*pFirst);
    return pDest;
}
}

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140170310
{
    Entry_1401705E0* pFirst;                   // 0x00
    Entry_1401705E0* pAssign;                  // 0x08
    Entry_1401705E0* pLast;                    // 0x10
};

extern Entry_1401705E0* g_00000001418FCA70;    // 0x00000001418FCA70
// iblis: differs the array's element type is known here (0x34 bytes, moved by 0x1401705E0)
extern unsigned long long g_00000001418FCA78;  // 0x00000001418FCA78
struct Capacity_140170310
{
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
static long long g_00000001418FCA80;           // 0x00000001418FCA80

static __forceinline Entry_1401705E0* MoveRange(Entry_1401705E0* pFirst, Entry_1401705E0* pLast, Entry_1401705E0* pTo)
{
    Param0_1401705E0 t = { pFirst };
    return sub_00000001401705E0(t, pLast, pTo);
}

struct Vector_140170310
{
    Gap_140170310 InsertGap(Entry_1401705E0* pPosition, unsigned long long n);
};

// Makes room for n elements at a position of the one array it is used for (the link filled in its address), growing the
// array when it is full.
// 0x0000000140170310
Gap_140170310 Vector_140170310::InsertGap(Entry_1401705E0* pPosition, unsigned long long n)
{
    Capacity_140170310* pCapacity = (Capacity_140170310*)&g_00000001418FCA80;
    Gap_140170310 tGap;
    unsigned long long nIndex = pPosition - g_00000001418FCA70;
    unsigned long long nOldSize = g_00000001418FCA78;
    g_00000001418FCA78 += n;
    unsigned long long nNew = g_00000001418FCA78;
    if (nNew <= pCapacity->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            MoveRange(g_00000001418FCA70 + (nOldSize - n), g_00000001418FCA70 + nOldSize, g_00000001418FCA70 + nOldSize);
            Entry_1401705E0* pTo = g_00000001418FCA70 + nOldSize;
            Entry_1401705E0* pLast = g_00000001418FCA70 + (nOldSize - n);
            while (pLast != pPosition)
                *--pTo = static_cast<Entry_1401705E0&&>(*--pLast);
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            MoveRange(pPosition, g_00000001418FCA70 + nOldSize, g_00000001418FCA70 + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = g_00000001418FCA70 + nOldSize;
            tGap.pLast = g_00000001418FCA70 + (nIndex + n);
        }
    }
    else
    {
        unsigned long long nGrown = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        pCapacity->nCapacity = nNew;
        Entry_1401705E0* pNew = (Entry_1401705E0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1401705E0), 0x10);
        Entry_1401705E0* pFirst = MoveRange(g_00000001418FCA70, pPosition, pNew);
        MoveRange(pPosition, g_00000001418FCA70 + nOldSize, pFirst + n);
        sub_0000000140170560(g_00000001418FCA70, g_00000001418FCA70 + nOldSize);
        if (g_00000001418FCA80 >= 0)
        {
            void* pMemory = g_00000001418FCA70;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        g_00000001418FCA70 = pNew;
        pCapacity->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + n;
    }
    return tGap;
}
