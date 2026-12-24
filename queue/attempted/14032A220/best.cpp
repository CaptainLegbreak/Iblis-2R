struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_1402201C0;
struct AllocatorVtbl_1402201C0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1402201C0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1402201C0
{
    AllocatorVtbl_1402201C0* pVtbl;
};

struct Element_1402201C0;
struct Array_1402201C0
{
    Element_1402201C0* pData;                 // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacityWord;         // 0x10
    Array_1402201C0() : pData(nullptr), nSize(0), nCapacityWord(0) {}
};
void sub_00000001402201C0(Array_1402201C0* pThis, Array_1402201C0* pOther);   // 0x00000001402201C0

struct Element_140208280;
struct Array_140208280
{
    Element_140208280* pData;                 // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacityWord;         // 0x10
    Array_140208280() : pData(nullptr), nSize(0), nCapacityWord(0) {}
};
void sub_0000000140208280(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280

struct Pair_14032A220
{
    unsigned long long aWords[2];
};

// A growable array of 16-byte entries; the capacity's top bit marks storage it does not own.
struct PairArray_14032A220
{
    Pair_14032A220* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63; // 0x10
            unsigned long long bNotOwned : 1;
        };
        long long nCapacityWord;
    };

    PairArray_14032A220(PairArray_14032A220&& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacityWord = 0;
        Pair_14032A220* pFirst = tOther.pData;
        if (tOther.nCapacityWord >= 0)
        {
            pData = pFirst;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.nCapacity = 0;
            tOther.pData = nullptr;
            tOther.nSize = 0;
            return;
        }
        Pair_14032A220* pLast = pFirst + tOther.nSize;
        unsigned long long nCount = pLast - pFirst;
        Allocator_1402201C0* pAllocator = (Allocator_1402201C0*)sub_0000000140B3AC60();
        void* (*pfnAllocate)(Allocator_1402201C0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        pData = (Pair_14032A220*)pfnAllocate(pAllocator, nCount * sizeof(Pair_14032A220), 0x10);
        nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFFull;
        Pair_14032A220* pDest = pData;
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
        nSize = nCount;
    }
};

// Two pointers moved together.
struct OwnedPair_14032A220
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    OwnedPair_14032A220(OwnedPair_14032A220&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
};

struct Record_14032A220
{
    unsigned short nType;                   // 0x00
    int nValue;                             // 0x04
    OwnedPair_14032A220 tOwner;             // 0x08
    PairArray_14032A220 tPairs;             // 0x18
    int n30;                                // 0x30
    unsigned char n34;                      // 0x34
    unsigned char n35;                      // 0x35
    unsigned long long n38;                 // 0x38
    Array_1402201C0 tFirst;                 // 0x40
    Array_140208280 tSecond;                // 0x58
    unsigned long long n70;                 // 0x70

    Record_14032A220(Record_14032A220&& tOther);
};

// Move constructor.
// 0x000000014032A220
Record_14032A220::Record_14032A220(Record_14032A220&& tOther)
    : nType(tOther.nType), nValue(tOther.nValue), tOwner(static_cast<OwnedPair_14032A220&&>(tOther.tOwner)),
      tPairs(static_cast<PairArray_14032A220&&>(tOther.tPairs)), n30(tOther.n30), n34(tOther.n34), n35(tOther.n35),
      n38(tOther.n38)
{
    sub_00000001402201C0(&tFirst, &tOther.tFirst);
    sub_0000000140208280(&tSecond, &tOther.tSecond);
    n70 = tOther.n70;
}
