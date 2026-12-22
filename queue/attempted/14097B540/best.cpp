// iblis: std:c++17
#include <new>
#include <intrin.h>

// The engine's default allocator, a static object.
struct IAllocator_141D0CEA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
extern IAllocator_141D0CEA0 g_0000000141D0CEA0;   // 0x0000000141D0CEA0

inline void* AllocateBytes(unsigned long long nSize, unsigned long long nAlignment)
{
    if (nSize == 0)
        return nullptr;
    return (&g_0000000141D0CEA0)->Allocate(nSize, nAlignment);
}

struct Entry_14097B4B0;
Entry_14097B4B0* sub_000000014097B4B0(const Entry_14097B4B0* pFirst, const Entry_14097B4B0* pLast, Entry_14097B4B0* pDest);   // 0x000000014097B4B0
struct Entry_14097B2E0;
Entry_14097B2E0* sub_000000014097B2E0(const Entry_14097B2E0* pFirst, const Entry_14097B2E0* pLast, Entry_14097B2E0* pDest);   // 0x000000014097B2E0
struct Entry_14097B1B0;
Entry_14097B1B0* sub_000000014097B1B0(const Entry_14097B1B0* pFirst, const Entry_14097B1B0* pLast, Entry_14097B1B0* pDest);   // 0x000000014097B1B0

struct Entry_14097B4B0 { char a[0x38]; };
struct Entry_14097B2E0 { char a[0x20]; };
struct Entry_14097B1B0 { char a[0x20]; };

inline Entry_14097B4B0* CopyRange(const Entry_14097B4B0* pFirst, const Entry_14097B4B0* pLast, Entry_14097B4B0* pDest) { return sub_000000014097B4B0(pFirst, pLast, pDest); }
inline Entry_14097B2E0* CopyRange(const Entry_14097B2E0* pFirst, const Entry_14097B2E0* pLast, Entry_14097B2E0* pDest) { return sub_000000014097B2E0(pFirst, pLast, pDest); }
inline Entry_14097B1B0* CopyRange(const Entry_14097B1B0* pFirst, const Entry_14097B1B0* pLast, Entry_14097B1B0* pDest) { return sub_000000014097B1B0(pFirst, pLast, pDest); }

struct Span_1408B6F00;
struct Array_1408B6F00
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    Array_1408B6F00(const Span_1408B6F00& tFrom);   // 0x00000001408B6F00
};

// A keyed array (0x20 bytes).
struct Entry_14097B540
{
    int nKey;                               // 0x00
    Array_1408B6F00 tValues;                // 0x08

    Entry_14097B540(const Entry_14097B540& tOther) : nKey(tOther.nKey), tValues((const Span_1408B6F00&)tOther.tValues) {}
};

inline Entry_14097B540* CopyRange(const Entry_14097B540* pFirst, const Entry_14097B540* pLast, Entry_14097B540* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_14097B540(*pFirst);
    return pDest;
}
inline unsigned long long* CopyRange(const unsigned long long* pFirst, const unsigned long long* pLast, unsigned long long* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) unsigned long long(*pFirst);
    return pDest;
}

template <class T>
struct Vector_14097B540
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;                  // 0x10

    Vector_14097B540(const Vector_14097B540& tOther) : pData(nullptr), nSize(0), nCapacity(0)
    {
        const T* pFrom = tOther.pData;
        const T* pEnd = pFrom + tOther.nSize;
        Assign(pFrom, pEnd);
    }
    __forceinline void Assign(const T* pFrom, const T* pEnd)
    {
        unsigned long long nCount = pEnd - pFrom;
        T* pTo = (T*)AllocateBytes(nCount * sizeof(T), 8);
        pData = pTo;
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
        CopyRange(pFrom, pEnd, pTo);
        nSize = nCount;
    }
};

struct ControlBlock_14097B540
{
    void* pVtbl;                            // 0x00
    volatile long nUses;                    // 0x08
};

inline bool IncrementIfNonZero(ControlBlock_14097B540* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nMore = nCount + 1;
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nMore, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

// A shared pointer made by locking a weak one: empty when the object is gone.
struct SharedPtr_14097B540
{
    void* pAllocator;                       // 0x00
    void* pObject;                          // 0x08
    ControlBlock_14097B540* pControl;       // 0x10

    SharedPtr_14097B540(const SharedPtr_14097B540& tOther) : pAllocator(tOther.pAllocator), pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (pControl && !IncrementIfNonZero(pControl))
            pObject = nullptr;
    }
};

struct Vec2_14097B540 { float x, y; };

struct Description_14097B540
{
    SharedPtr_14097B540 tOwner;                             // 0x000
    int n18;                                                // 0x018
    Vector_14097B540<Entry_14097B4B0> t20;                  // 0x020
    bool b38;                                               // 0x038
    Vector_14097B540<Entry_14097B540> t40;                  // 0x040
    bool b58;                                               // 0x058
    Vector_14097B540<Entry_14097B2E0> t60;                  // 0x060
    bool b78;                                               // 0x078
    Vector_14097B540<Entry_14097B1B0> t80;                  // 0x080
    bool b98;                                               // 0x098
    Vector_14097B540<unsigned long long> tA0;               // 0x0A0
    float aB8[16];                                          // 0x0B8
    short nF8;                                              // 0x0F8
    int aFC[4];                                             // 0x0FC
    int n10C;                                               // 0x10C
    int n110;                                               // 0x110
    Vec2_14097B540 t114;                                         // 0x114
    short n11C;                                             // 0x11C
    bool b11E;                                              // 0x11E
    bool b11F;                                              // 0x11F
    int n120;                                               // 0x120

    Description_14097B540(const Description_14097B540& tOther);
};

// Copies the description.
// 0x000000014097B540
Description_14097B540::Description_14097B540(const Description_14097B540& tOther) = default;
