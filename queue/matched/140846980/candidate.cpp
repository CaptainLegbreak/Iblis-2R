typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct String_1401F2B60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                     // 0x18

    String_1401F2B60(const String_1401F2B60& tOther);   // 0x00000001401F2B60
    // iblis: differs its copy constructor; verified as a function taking the source as a string view
};

struct RefCount_140846980
{
    void* pVtbl;
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct WeakPtr_140846980
{
    void* pObject;
    RefCount_140846980* pRep;

    WeakPtr_140846980(const WeakPtr_140846980& tOther)
        : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};

struct OptionalByte_140846980
{
    unsigned char nValue;
    bool bEngaged;

    OptionalByte_140846980(const OptionalByte_140846980& tOther)
        : bEngaged(tOther.bEngaged)
    {
        if (bEngaged)
            nValue = tOther.nValue;
    }
};

struct Named_140846980
{
    int nId;                                // 0x00
    String_1401F2B60 tName;                 // 0x08
};

struct Tail_140846980
{
    unsigned char nC0;                      // 0xC0
    OptionalByte_140846980 tC1;             // 0xC1
    WeakPtr_140846980 tC8;                  // 0xC8
};

struct Element_140846980
{
    Named_140846980 t00;                    // 0x00
    Named_140846980 t60;                    // 0x60
    Tail_140846980 tC0;
};

template <class T>
inline T* CopyRange_140846980(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

// Copy-constructs [pFirst, pLast) into the uninitialised storage at pDest.
// 0x0000000140846980
void sub_0000000140846980(void* pUnused, const Element_140846980* pFirst, const Element_140846980* pLast, Element_140846980* pDest)
{
    CopyRange_140846980(pFirst, pLast, pDest);
}
