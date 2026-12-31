#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// A counted reference whose object starts with its count.
struct Ref_140864C30
{
    long volatile* p;

    Ref_140864C30(const Ref_140864C30& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(p, 1);
    }
};

struct Block_140864C30
{
    int a[8];
};

struct Record_140864C30
{
    unsigned long long n00;                 // 0x00
    Block_140864C30 t08;                    // 0x08
    Ref_140864C30 tRef28;                   // 0x28
    Ref_140864C30 tRef30;                   // 0x30
    Ref_140864C30 tRef38;                   // 0x38
    Ref_140864C30 tRef40;                   // 0x40
    Ref_140864C30 tRef48;                   // 0x48
    Ref_140864C30 tRef50;                   // 0x50
    Ref_140864C30 tRef58;                   // 0x58
    Ref_140864C30 tRef60;                   // 0x60

    Record_140864C30(const Record_140864C30& tOther) = default;
    Record_140864C30& operator=(const Record_140864C30& tOther);   // 0x0000000140864C30
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140866980
{
    Record_140864C30* pFirst;               // 0x00
    Record_140864C30* pAssign;              // 0x08
    Record_140864C30* pLast;                // 0x10
};
struct Vector_140866980
{
    Record_140864C30* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140866980 InsertGap(Record_140864C30* pWhere, unsigned long long nCount);   // 0x0000000140866980
    Record_140864C30* Insert(Record_140864C30* pWhere, const Record_140864C30* pFirst, const Record_140864C30* pLast);
};

// Assigns a range over existing records.
inline Record_140864C30* CopyRange(const Record_140864C30* p, const Record_140864C30* pEnd, Record_140864C30* pTo)
{
    // Non-original empty loop: it only settles in which order the compiler adds two addresses.
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}
    if (p != pEnd)
    {
        const long long nDelta = (char*)pTo - (const char*)p;
        do
        {
            *(Record_140864C30*)((char*)p + nDelta) = *p;
            ++p;
        } while (p != pEnd);
    }
    return pTo;
}
// Makes copies of a range in raw memory.
inline Record_140864C30* CopyConstruct(const Record_140864C30* p, const Record_140864C30* pEnd, Record_140864C30* pTo)
{
    for (; p != pEnd; ++p, ++pTo)
        new (pTo) Record_140864C30(*p);
    return pTo;
}

// Copies a range of records into the array at a place; the answer is where the first one ended up.
// 0x0000000140866790
Record_140864C30* Vector_140866980::Insert(Record_140864C30* pWhere, const Record_140864C30* pFirst, const Record_140864C30* pLast)
{
    const Record_140864C30* pStop = pLast;
    const Record_140864C30*& pTheLast = pStop;
    const long long nIndex = pWhere - pData;
    const Gap_140866980 tGap = InsertGap(pWhere, pTheLast - pFirst);
    Record_140864C30* const pRaw = tGap.pAssign;
    Record_140864C30* const& pGap = tGap.pFirst;
    const long long nAssign = pRaw - pGap;
    if (nAssign != 0)
    {
        const Record_140864C30* const pMiddle = pFirst + nAssign;
        CopyRange(pFirst, pMiddle, pGap);
        pFirst = pMiddle;
    }
    CopyConstruct(pFirst, pTheLast, pRaw);
    return pData + nIndex;
}
