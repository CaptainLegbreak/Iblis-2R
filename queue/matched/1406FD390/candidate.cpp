// iblis: std:c++17
// std::vector<record>::emplace(where) with a default-constructed 0x290-byte record, reallocation inlined; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

// Two pointers owned together; moving takes both and clears them in the source.
struct OwnedPair_14057DBE0
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14057DBE0(OwnedPair_14057DBE0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
};

struct Block_14057DBE0
{
    unsigned long long aValues[8];              // 0x00
};

struct Record_14057DBE0
{
    unsigned long long nValue;                  // 0x000
    String_1402A5050 tName;                     // 0x008
    Inner_14051EDB0 tFirst;                     // 0x0C0
    Inner_14051EDB0 tSecond;                    // 0x118
    Block_14057DBE0 tBlock;                     // 0x170
    String_1402A5050 tPath;                     // 0x1B0
    OwnedPair_14057DBE0 tPairA;                 // 0x268
    OwnedPair_14057DBE0 tPairB;                 // 0x278
    unsigned char nFlag;                        // 0x288

    Record_14057DBE0(Record_14057DBE0&& tOther);   // 0x000000014057DBE0
};

struct Allocator_1406FD390;
struct AllocTable_1406FD390
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1406FD390* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_1406FD390
{
    AllocTable_1406FD390* pTable;
};
struct IAllocator_14053D7B0;
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_140578440 { char aData[0x290]; };
struct Record_1406FC690;
void sub_00000001406FC690(void* pAllocator, Record_1406FC690* pThis, const Record_1406FC690* pOther);   // 0x00000001406FC690
struct Vector_1406F61D0;
void sub_00000001406F61D0(Vector_1406F61D0* pVector, Element_140578440* pNew, U64 nSize, U64 nCapacity);   // 0x00000001406F61D0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_1406FD390
{
    Element_140578440* pFirst;              // 0x00
    Element_140578440* pLast;               // 0x08
    Element_140578440* pEnd;                // 0x10

    Element_140578440* sub_00000001406FD390(Element_140578440* pWhere, const Element_140578440& tValue);
};

static inline void Move_1406FD390(Element_140578440* pTo, Element_140578440* pFrom)
{
    new (pTo) Record_14057DBE0(std::move(*(Record_14057DBE0*)pFrom));
}

// 0x00000001406FD390
Element_140578440* Owner_1406FD390::sub_00000001406FD390(Element_140578440* pWhere, const Element_140578440& tValue)
{
    Element_140578440* const pOldFirst = pFirst;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pLast - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_00000001401B4B70();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = pEnd - pOldFirst;
    U64 nNewCapacity = nMax;
    const U64& nSize = nNewSize;
if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nSize)
            nNewCapacity = nSize;
    }
    Allocator_1406FD390* pAllocator = (Allocator_1406FD390*)sub_00000001406DC3E0();
    void* (*pfnAllocate)(Allocator_1406FD390*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_140578440* const pNew = (Element_140578440*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_140578440), 0x10);
    Element_140578440* const pAt = pNew + nWhereOff;
    Element_140578440* const& pNewRecord = pAt;
    sub_00000001406FC690(nullptr, (Record_1406FC690*)pNewRecord, (const Record_1406FC690*)&tValue);
    if (pWhere == pLast)
    {
        Element_140578440* pDest = pNew;
        for (Element_140578440* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_00000001406FC690(nullptr, (Record_1406FC690*)pDest, (const Record_1406FC690*)p);
    }
    else
    {
        Element_140578440* pDest = pNew;
        for (Element_140578440* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_1406FD390(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_140578440* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_1406FD390(pDest, p);
    }
    sub_00000001406F61D0((Vector_1406F61D0*)this, pNew, nSize, nNewCapacity);
    return pNewRecord;
}
