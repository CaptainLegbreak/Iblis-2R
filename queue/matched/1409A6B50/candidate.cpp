// iblis: std:c++17
#include <new>


struct Entry_1409A6C90;
struct Array_1409A6C90;
Entry_1409A6C90* sub_00000001409A6C90(Array_1409A6C90* pArray, const int* pKey);   // 0x00000001409A6C90
struct Array_000000014088CAD0;
void* sub_000000014088CAD0(Array_000000014088CAD0* pArray, unsigned long long nMinCapacity);   // 0x000000014088CAD0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

void sub_000000014088CA20(Array_000000014088CAD0* pThis, unsigned long long nRequired);   // 0x000000014088CA20

struct Vec3_1409A6D00 { float x, y, z; Vec3_1409A6D00() : x(0), y(0), z(0) {} };
struct Value_1409A6D00
{
    Vec3_1409A6D00 t;                       // 0x00
    bool b = false;                         // 0x0C
};
// The same value as the push constructs it: its first float only from the zero fill (non-original stand-in).
struct Pair_1409A6B50 { float y, z; Pair_1409A6B50() : y(0), z(0) {} };
struct NewValue_1409A6B50
{
    float x;                                // 0x00
    Pair_1409A6B50 t;                       // 0x04
    bool b = false;                         // 0x0C
};
struct Entry_1409A6D00
{
    int nKey;                               // 0x00
    Value_1409A6D00 tValue;                 // 0x04

    Entry_1409A6D00() : nKey(0), tValue() {}
    Entry_1409A6D00(const Entry_1409A6D00& t) : nKey(t.nKey), tValue(t.tValue) {}
    Entry_1409A6D00& operator=(const Entry_1409A6D00& t) { nKey = t.nKey; tValue = t.tValue; return *this; }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409A6D00
{
    Entry_1409A6D00* pFirst;                // 0x00
    Entry_1409A6D00* pAssign;               // 0x08
    Entry_1409A6D00* pLast;                 // 0x10
};

static __forceinline void AssignNew(Entry_1409A6D00* p)
{
    Entry_1409A6D00 t;
    *p = t;
}
static __forceinline void Fill(Entry_1409A6D00* pFirst, Entry_1409A6D00* pAssign)
{
    if (pFirst == pAssign)
        new (pAssign) Entry_1409A6D00();
    else
        *pFirst = Entry_1409A6D00();
}
static __forceinline void Fill(const Gap_1409A6D00& tGap) { Fill(tGap.pFirst, tGap.pAssign); }

struct Vector_1409A6D00
{
    Entry_1409A6D00* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_1409A6D00* CopyRange(const Entry_1409A6D00* p, const Entry_1409A6D00* pEnd, Entry_1409A6D00* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1409A6D00(*p);
        return pTo;
    }
    static __forceinline void MoveBackward(const Entry_1409A6D00* pFirst, const Entry_1409A6D00* pLast, Entry_1409A6D00* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    __declspec(noinline) Gap_1409A6D00 InsertGap(Entry_1409A6D00* pPosition);

    __forceinline void MakeRoom(Entry_1409A6D00* pPosition, Entry_1409A6D00*& pFirst, Entry_1409A6D00*& pAssign)
    {
        Gap_1409A6D00 tGap = InsertGap(pPosition);
        pFirst = tGap.pFirst;
        pAssign = tGap.pAssign;
    }
    __forceinline Entry_1409A6D00* PushBack()
    {
        if (nSize == nCapacity)
            sub_000000014088CA20((Array_000000014088CAD0*)this, nCapacity + 1);
        Entry_1409A6D00* p = pData + nSize;
        p->nKey = 0;
        new (&p->tValue) NewValue_1409A6B50();
        ++nSize;
        return p;
    }
    __forceinline Entry_1409A6D00* Insert(Entry_1409A6D00* pPosition)
    {
        long long nIndex = pPosition - pData;
        Entry_1409A6D00* pFirst;
        Entry_1409A6D00* pAssign;
        {
            Gap_1409A6D00 tGap = InsertGap(pPosition);
            pFirst = tGap.pFirst;
            pAssign = tGap.pAssign;
        }
        Fill(pFirst, pAssign);
        return pData + nIndex;
    }
};
// Makes room for one element at a position, growing the array when it is full.
// 0x00000001409A6D00
Gap_1409A6D00 Vector_1409A6D00::InsertGap(Entry_1409A6D00* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Gap_1409A6D00 tGap;
    unsigned long long nIndex = pPosition - pData;
    unsigned long long nOldSize = nSize;
    nSize += n;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        
        if (nIndex + n < nOldSize)
        {
            CopyRange(pData + (nOldSize - n), pData + nOldSize, pData + nOldSize);
            MoveBackward(pPosition, pData + (nOldSize - n), pData + nOldSize);
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyRange(pPosition, pData + nOldSize, pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pData + nOldSize;
            tGap.pLast = pData + (nIndex + n);
        }
    }
    else
    {
        Entry_1409A6D00* pNew = (Entry_1409A6D00*)sub_000000014088CAD0(reinterpret_cast<Array_000000014088CAD0*>(this), nNew);
        Entry_1409A6D00* pFirst = CopyRange(pData, pPosition, pNew);
        Entry_1409A6D00* pAfter = pFirst + n;
        CopyRange(pPosition, pData + nOldSize, pAfter);
        if (!bNotOwned && pData)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}

extern Vector_1409A6D00* g_0000000141DEAB28;   // 0x0000000141DEAB28

// Returns the value for a key in the sorted array, adding a zeroed entry for it when there is none.
// 0x00000001409A6B50
Value_1409A6D00* sub_00000001409A6B50(void* pUnused, const int* pKey)
{
    Vector_1409A6D00* pMap = g_0000000141DEAB28;
    Entry_1409A6D00* p = (Entry_1409A6D00*)sub_00000001409A6C90((Array_1409A6C90*)pMap, pKey);
    if (p == pMap->pData + pMap->nSize)
        p = pMap->PushBack();
    else if (*pKey < p->nKey)
        p = pMap->Insert(p);
    p->nKey = *pKey;
    return &p->tValue;
}
