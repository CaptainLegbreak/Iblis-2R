// iblis: std:c++17
// std::vector<record>::emplace(where) with a default-constructed 0x290-byte record, reallocation inlined; returns the new record.
#include <new>
#include <utility>
typedef unsigned long long U64;

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

// Two pointers owned together; moving takes both and clears them in the source.
struct OwnedPair_14050F1D0
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14050F1D0(OwnedPair_14050F1D0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
};

struct Block_14050F1D0
{
    unsigned long long aValues[8];              // 0x00
};

struct Record_14050F1D0
{
    unsigned long long nValue;                  // 0x000
    String_14025D300 tName;                     // 0x008
    Inner_1404B0A80 tFirst;                     // 0x0C0
    Inner_1404B0A80 tSecond;                    // 0x118
    Block_14050F1D0 tBlock;                     // 0x170
    String_14025D300 tPath;                     // 0x1B0
    OwnedPair_14050F1D0 tPairA;                 // 0x268
    OwnedPair_14050F1D0 tPairB;                 // 0x278
    unsigned char nFlag;                        // 0x288

    Record_14050F1D0(Record_14050F1D0&& tOther);   // 0x000000014050F1D0
};

struct Allocator_14068D760;
struct AllocTable_14068D760
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14068D760* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_14068D760
{
    AllocTable_14068D760* pTable;
};
struct Registry_14066C7B0;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_140509A30 { char aData[0x290]; };
struct Record_14068CA60;
void sub_000000014068CA60(void* pAllocator, Record_14068CA60* pThis, const Record_14068CA60* pOther);   // 0x000000014068CA60
struct Vector_1406865A0;
void sub_00000001406865A0(Vector_1406865A0* pVector, Element_140509A30* pNew, U64 nSize, U64 nCapacity);   // 0x00000001406865A0
[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_14068D760
{
    Element_140509A30* pFirst;              // 0x00
    Element_140509A30* pLast;               // 0x08
    Element_140509A30* pEnd;                // 0x10

    Element_140509A30* sub_000000014068D760(Element_140509A30* pWhere, const Element_140509A30& tValue);
};

static inline void Move_14068D760(Element_140509A30* pTo, Element_140509A30* pFrom)
{
    new (pTo) Record_14050F1D0(std::move(*(Record_14050F1D0*)pFrom));
}

// 0x000000014068D760
Element_140509A30* Owner_14068D760::sub_000000014068D760(Element_140509A30* pWhere, const Element_140509A30& tValue)
{
    Element_140509A30* const pOldFirst = pFirst;
    const U64 nWhereOff = pWhere - pOldFirst;
    const U64 nOldSize = pLast - pOldFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_0000000140177220();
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
    Allocator_14068D760* pAllocator = (Allocator_14068D760*)sub_000000014066C7B0();
    void* (*pfnAllocate)(Allocator_14068D760*, U64, U64) = pAllocator->pTable->pfnAllocate;
    Element_140509A30* const pNew = (Element_140509A30*)pfnAllocate(pAllocator, nNewCapacity * sizeof(Element_140509A30), 0x10);
    Element_140509A30* const pAt = pNew + nWhereOff;
    Element_140509A30* const& pNewRecord = pAt;
    sub_000000014068CA60(nullptr, (Record_14068CA60*)pNewRecord, (const Record_14068CA60*)&tValue);
    if (pWhere == pLast)
    {
        Element_140509A30* pDest = pNew;
        for (Element_140509A30* p = pFirst, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            sub_000000014068CA60(nullptr, (Record_14068CA60*)pDest, (const Record_14068CA60*)p);
    }
    else
    {
        Element_140509A30* pDest = pNew;
        for (Element_140509A30* p = pFirst; p != pWhere; ++pDest, ++p)
            Move_14068D760(pDest, p);
        pDest = pNewRecord + 1;
        for (Element_140509A30* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)
            Move_14068D760(pDest, p);
    }
    sub_00000001406865A0((Vector_1406865A0*)this, pNew, nSize, nNewCapacity);
    return pNewRecord;
}
