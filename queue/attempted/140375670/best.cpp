struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_1402670A0;
struct AllocatorVtbl_1402670A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1402670A0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1402670A0
{
    AllocatorVtbl_1402670A0* pVtbl;
};

struct Element_1402670A0;
struct Array_1402670A0
{
    Element_1402670A0* pData;                 // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacityWord;         // 0x10
    Array_1402670A0() : pData(nullptr), nSize(0), nCapacityWord(0) {}
};
void sub_00000001402670A0(Array_1402670A0* pThis, Array_1402670A0* pOther);   // 0x00000001402670A0

struct Element_14024D5D0;
struct Array_14024D5D0
{
    Element_14024D5D0* pData;                 // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacityWord;         // 0x10
    Array_14024D5D0() : pData(nullptr), nSize(0), nCapacityWord(0) {}
};
void sub_000000014024D5D0(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0

struct Pair_140375670
{
    unsigned long long aWords[2];
};

// A growable array of 16-byte entries; the capacity's top bit marks storage it does not own.
struct PairArray_140375670
{
    Pair_140375670* pData;                  // 0x00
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

    PairArray_140375670(PairArray_140375670&& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacityWord = 0;
        Pair_140375670* pFirst = tOther.pData;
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
        Pair_140375670* pLast = pFirst + tOther.nSize;
        unsigned long long nCount = pLast - pFirst;
        Allocator_1402670A0* pAllocator = (Allocator_1402670A0*)sub_0000000140BB4BD0();
        void* (*pfnAllocate)(Allocator_1402670A0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        pData = (Pair_140375670*)pfnAllocate(pAllocator, nCount * sizeof(Pair_140375670), 0x10);
        nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFFull;
        Pair_140375670* pDest = pData;
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
        nSize = nCount;
    }
};

// Two pointers moved together.
struct OwnedPair_140375670
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    OwnedPair_140375670(OwnedPair_140375670&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
};

struct Record_140375670
{
    unsigned short nType;                   // 0x00
    int nValue;                             // 0x04
    OwnedPair_140375670 tOwner;             // 0x08
    PairArray_140375670 tPairs;             // 0x18
    int n30;                                // 0x30
    unsigned char n34;                      // 0x34
    unsigned char n35;                      // 0x35
    unsigned long long n38;                 // 0x38
    Array_1402670A0 tFirst;                 // 0x40
    Array_14024D5D0 tSecond;                // 0x58
    unsigned long long n70;                 // 0x70

    Record_140375670(Record_140375670&& tOther);
};

// Move constructor.
// 0x0000000140375670
Record_140375670::Record_140375670(Record_140375670&& tOther)
    : nType(tOther.nType), nValue(tOther.nValue), tOwner(static_cast<OwnedPair_140375670&&>(tOther.tOwner)),
      tPairs(static_cast<PairArray_140375670&&>(tOther.tPairs)), n30(tOther.n30), n34(tOther.n34), n35(tOther.n35),
      n38(tOther.n38)
{
    sub_00000001402670A0(&tFirst, &tOther.tFirst);
    sub_000000014024D5D0(&tSecond, &tOther.tSecond);
    n70 = tOther.n70;
}
