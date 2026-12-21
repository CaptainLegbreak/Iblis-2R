typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct String_140237810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                     // 0x18

    String_140237810(const String_140237810& tOther);   // 0x0000000140237810
    // iblis: differs its copy constructor; verified as a function taking the source as a string view
};

struct RefCount_1408B7E80
{
    void* pVtbl;
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct WeakPtr_1408B7E80
{
    void* pObject;
    RefCount_1408B7E80* pRep;

    WeakPtr_1408B7E80(const WeakPtr_1408B7E80& tOther)
        : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};

struct OptionalByte_1408B7E80
{
    unsigned char nValue;
    bool bEngaged;

    OptionalByte_1408B7E80(const OptionalByte_1408B7E80& tOther)
        : bEngaged(tOther.bEngaged)
    {
        if (bEngaged)
            nValue = tOther.nValue;
    }
};

struct Named_1408B7E80
{
    int nId;                                // 0x00
    String_140237810 tName;                 // 0x08
};

struct Tail_1408B7E80
{
    unsigned char nC0;                      // 0xC0
    OptionalByte_1408B7E80 tC1;             // 0xC1
    WeakPtr_1408B7E80 tC8;                  // 0xC8
};

struct Element_1408B7E80
{
    Named_1408B7E80 t00;                    // 0x00
    Named_1408B7E80 t60;                    // 0x60
    Tail_1408B7E80 tC0;
};

template <class T>
inline T* CopyRange_1408B7E80(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

// Copy-constructs [pFirst, pLast) into the uninitialised storage at pDest.
// 0x00000001408B7E80
void sub_00000001408B7E80(void* pUnused, const Element_1408B7E80* pFirst, const Element_1408B7E80* pLast, Element_1408B7E80* pDest)
{
    CopyRange_1408B7E80(pFirst, pLast, pDest);
}
