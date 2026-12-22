// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    unsigned long long aData[23];

    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
};
struct Buffer_1405BAC00;
void sub_00000001405BC490(Buffer_1405BAC00* pTo, const Buffer_1405BAC00* pFrom);   // 0x00000001405BC490
struct Buffer_1405BAC00
{
    unsigned long long aData[3];

    __forceinline Buffer_1405BAC00(const Buffer_1405BAC00& tOther) { sub_00000001405BC490(this, &tOther); }
};
struct Entry_1405BAFA0
{
    int nKind;
    String_1402A5050 tText;
    int nValue;
    Buffer_1405BAC00 tBuffer;
    unsigned char bFlag;

    __forceinline Entry_1405BAFA0(Entry_1405BAFA0&& tOther) : nKind(tOther.nKind), tText(static_cast<String_1402A5050&&>(tOther.tText)), nValue(tOther.nValue), tBuffer(tOther.tBuffer), bFlag(tOther.bFlag) {}
    Entry_1405BAFA0& operator=(Entry_1405BAFA0&& tOther);   // 0x00000001405BAC00
};
Entry_1405BAFA0* sub_00000001405C0230(Entry_1405BAFA0* pFirst, Entry_1405BAFA0* pLast, Entry_1405BAFA0* pDest);   // 0x00000001405C0230
void sub_00000001405C02D0(Entry_1405BAFA0* pFirst, Entry_1405BAFA0* pLast);   // 0x00000001405C02D0

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1405BAFA0
{
    Entry_1405BAFA0* pFirst;                        // 0x00
    Entry_1405BAFA0* pAssign;                       // 0x08
    Entry_1405BAFA0* pLast;                         // 0x10
};

struct Vector_1405BAFA0
{
    Entry_1405BAFA0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // The element so many bytes from the start.
    __forceinline Entry_1405BAFA0* AtOffset(unsigned long long n) { return (Entry_1405BAFA0*)((char*)pData + n); }
    static __forceinline Entry_1405BAFA0* CopyRange(Entry_1405BAFA0* const& pStart, Entry_1405BAFA0* const& pStop, Entry_1405BAFA0* const& pInto)
    {
        Entry_1405BAFA0* p = pStart;
        Entry_1405BAFA0* pEnd = pStop;
        Entry_1405BAFA0* pTo = pInto;
        return sub_00000001405C0230(p, pEnd, pTo);
    }
    static __forceinline Entry_1405BAFA0* CopyTail(Entry_1405BAFA0* const& pStart, Entry_1405BAFA0* const& pStop, Entry_1405BAFA0* const& pInto)
    {
        Entry_1405BAFA0* p = pStart;
        Entry_1405BAFA0* pEnd = pStop;
        Entry_1405BAFA0* pTo = pInto;
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_1405BAFA0(static_cast<Entry_1405BAFA0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Entry_1405BAFA0* pFirst, Entry_1405BAFA0* pLast, Entry_1405BAFA0* pTo)
    {
        while (pFirst != pLast)
            *--pTo = static_cast<Entry_1405BAFA0&&>(*--pLast);
    }
    Gap_1405BAFA0 InsertGap(Entry_1405BAFA0* pPosition);
};
extern Vector_1405BAFA0 g_0000000141E4B1D8;   // 0x0000000141E4B1D8

// Makes room for one element at a position, growing the array when it is full.
// 0x00000001405BAFA0
Gap_1405BAFA0 Vector_1405BAFA0::InsertGap(Entry_1405BAFA0* pPosition)
{
    unsigned long long n = 1;                       // every caller passes 1: LTCG made the count a constant
    Vector_1405BAFA0* pThis = &g_0000000141E4B1D8;
    Gap_1405BAFA0 tGap;
    unsigned long long nIndex = pPosition - pThis->pData;
    unsigned long long nOldSize = pThis->nSize;
    unsigned long long nOldBytes = nOldSize * sizeof(Entry_1405BAFA0);
    pThis->nSize += n;
    unsigned long long nNew = pThis->nSize;
    if (nNew <= pThis->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            CopyRange(pThis->pData + (nOldSize - n), pThis->AtOffset(nOldBytes), pThis->AtOffset(nOldBytes));
            MoveBackward(pPosition, pThis->pData + (nOldSize - n), pThis->AtOffset(nOldBytes));
            tGap.pFirst = pPosition;
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            CopyTail(pPosition, pThis->AtOffset(nOldBytes), pThis->pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = pThis->AtOffset(nOldBytes);
            tGap.pLast = pThis->pData + (nIndex + n);
        }
    }
    else
    {
        unsigned long long nGrown = pThis->nCapacity + (pThis->nCapacity >> 1);
        nNew = nGrown >= nNew ? nGrown : nNew;
        pThis->nCapacity = nNew;
        Entry_1405BAFA0* pNew = (Entry_1405BAFA0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1405BAFA0), 0x10);
        Entry_1405BAFA0* pFirst = CopyRange(pThis->pData, pPosition, pNew);
        Entry_1405BAFA0* pAfter = pFirst + n;
        CopyRange(pPosition, pThis->AtOffset(nOldBytes), pAfter);
        sub_00000001405C02D0(pThis->pData, pThis->AtOffset(nOldBytes));
        if (!pThis->bNotOwned)
        {
            void* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
