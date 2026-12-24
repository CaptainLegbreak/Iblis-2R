// iblis: std:c++17
class RefCount_0000000140847080;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140097000
{
    void* pObject;                             // 0x00
    RefCount_0000000140847080* pRep;           // 0x08
    void MoveFrom(SharedPtr_140097000& other)
    {
        pObject = other.pObject;
        pRep = other.pRep;
        other.pObject = 0;
        other.pRep = 0;
    }
};
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

#pragma pack(push, 4)
struct Entry_1401ADF30
{
    SharedPtr_140097000 tShared;               // 0x00
    int n10;                                   // 0x10
    void* p14;                                 // 0x14
    struct { float x, y; } t1C;                // 0x1C
    int n24;                                   // 0x24
    int n28;                                   // 0x28
    int n2C;                                   // 0x2C
    int n30;                                   // 0x30

    void MoveFrom(Entry_1401ADF30& other)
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
    __forceinline Entry_1401ADF30& operator=(Entry_1401ADF30&& other)
    {
        sub_0000000140097000(&tShared, &other.tShared);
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
void sub_00000001401ADEB0(Entry_1401ADF30* pFirst, Entry_1401ADF30* pLast);   // 0x00000001401ADEB0
// iblis: differs the same 0x34-byte entry, under the name its move function gave it

namespace
{
// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_1401ADF30 { Entry_1401ADF30* value; };
// Moves a range of entries into uninitialized storage and returns the end of the copies. Its body is here because the
// link knew which registers it leaves alone (r10).
// 0x00000001401ADF30
__declspec(noinline) Entry_1401ADF30* sub_00000001401ADF30(Param0_1401ADF30 pFirst_p, Entry_1401ADF30* pLast, Entry_1401ADF30* pDest)
{
    Entry_1401ADF30* pFirst = pFirst_p.value;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        pDest->MoveFrom(*pFirst);
    return pDest;
}
}

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1401ADC60
{
    Entry_1401ADF30* pFirst;                   // 0x00
    Entry_1401ADF30* pAssign;                  // 0x08
    Entry_1401ADF30* pLast;                    // 0x10
};

extern Entry_1401ADF30* g_00000001419EBAE0;    // 0x00000001419EBAE0
// iblis: differs the array's element type is known here (0x34 bytes, moved by 0x1401ADF30)
extern unsigned long long g_00000001419EBAE8;  // 0x00000001419EBAE8
struct Capacity_1401ADC60
{
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
static long long g_00000001419EBAF0;           // 0x00000001419EBAF0

static __forceinline Entry_1401ADF30* MoveRange(Entry_1401ADF30* pFirst, Entry_1401ADF30* pLast, Entry_1401ADF30* pTo)
{
    Param0_1401ADF30 t = { pFirst };
    return sub_00000001401ADF30(t, pLast, pTo);
}

struct Vector_1401ADC60
{
    Gap_1401ADC60 InsertGap(Entry_1401ADF30* pPosition, unsigned long long n);
};

// Makes room for n elements at a position of the one array it is used for (the link filled in its address), growing the
// array when it is full.
// 0x00000001401ADC60
Gap_1401ADC60 Vector_1401ADC60::InsertGap(Entry_1401ADF30* pPosition, unsigned long long n)
{
    Capacity_1401ADC60* pCapacity = (Capacity_1401ADC60*)&g_00000001419EBAF0;
    Gap_1401ADC60 tGap;
    unsigned long long nIndex = pPosition - g_00000001419EBAE0;
    unsigned long long nOldSize = g_00000001419EBAE8;
    g_00000001419EBAE8 += n;
    unsigned long long nNew = g_00000001419EBAE8;
    if (nNew <= pCapacity->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            MoveRange(g_00000001419EBAE0 + (nOldSize - n), g_00000001419EBAE0 + nOldSize, g_00000001419EBAE0 + nOldSize);
            Entry_1401ADF30* pTo = g_00000001419EBAE0 + nOldSize;
            Entry_1401ADF30* pLast = g_00000001419EBAE0 + (nOldSize - n);
            while (pLast != pPosition)
                *--pTo = static_cast<Entry_1401ADF30&&>(*--pLast);
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            MoveRange(pPosition, g_00000001419EBAE0 + nOldSize, g_00000001419EBAE0 + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = g_00000001419EBAE0 + nOldSize;
            tGap.pLast = g_00000001419EBAE0 + (nIndex + n);
        }
    }
    else
    {
        unsigned long long nGrown = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        pCapacity->nCapacity = nNew;
        Entry_1401ADF30* pNew = (Entry_1401ADF30*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1401ADF30), 0x10);
        Entry_1401ADF30* pFirst = MoveRange(g_00000001419EBAE0, pPosition, pNew);
        MoveRange(pPosition, g_00000001419EBAE0 + nOldSize, pFirst + n);
        sub_00000001401ADEB0(g_00000001419EBAE0, g_00000001419EBAE0 + nOldSize);
        if (g_00000001419EBAF0 >= 0)
        {
            void* pMemory = g_00000001419EBAE0;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        g_00000001419EBAE0 = pNew;
        pCapacity->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + n;
    }
    return tGap;
}
