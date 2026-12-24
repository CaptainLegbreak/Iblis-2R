// iblis: std:c++17
#include <new>
#include <intrin.h>

// The engine's default allocator, a static object.
struct IAllocator_141C1DCD0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
extern IAllocator_141C1DCD0 g_0000000141C1DCD0;   // 0x0000000141C1DCD0

inline void* AllocateBytes(unsigned long long nSize, unsigned long long nAlignment)
{
    if (nSize == 0)
        return nullptr;
    return (&g_0000000141C1DCD0)->Allocate(nSize, nAlignment);
}

struct Entry_140908A70;
Entry_140908A70* sub_0000000140908A70(const Entry_140908A70* pFirst, const Entry_140908A70* pLast, Entry_140908A70* pDest);   // 0x0000000140908A70
struct Entry_1409088A0;
Entry_1409088A0* sub_00000001409088A0(const Entry_1409088A0* pFirst, const Entry_1409088A0* pLast, Entry_1409088A0* pDest);   // 0x00000001409088A0
struct Entry_140908770;
Entry_140908770* sub_0000000140908770(const Entry_140908770* pFirst, const Entry_140908770* pLast, Entry_140908770* pDest);   // 0x0000000140908770

struct Entry_140908A70 { char a[0x38]; };
struct Entry_1409088A0 { char a[0x20]; };
struct Entry_140908770 { char a[0x20]; };

inline Entry_140908A70* CopyRange(const Entry_140908A70* pFirst, const Entry_140908A70* pLast, Entry_140908A70* pDest) { return sub_0000000140908A70(pFirst, pLast, pDest); }
inline Entry_1409088A0* CopyRange(const Entry_1409088A0* pFirst, const Entry_1409088A0* pLast, Entry_1409088A0* pDest) { return sub_00000001409088A0(pFirst, pLast, pDest); }
inline Entry_140908770* CopyRange(const Entry_140908770* pFirst, const Entry_140908770* pLast, Entry_140908770* pDest) { return sub_0000000140908770(pFirst, pLast, pDest); }

struct Span_140845A80;
struct Array_140845A80
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    Array_140845A80(const Span_140845A80& tFrom);   // 0x0000000140845A80
};

// A keyed array (0x20 bytes).
struct Entry_140908B00
{
    int nKey;                               // 0x00
    Array_140845A80 tValues;                // 0x08

    Entry_140908B00(const Entry_140908B00& tOther) : nKey(tOther.nKey), tValues((const Span_140845A80&)tOther.tValues) {}
};

inline Entry_140908B00* CopyRange(const Entry_140908B00* pFirst, const Entry_140908B00* pLast, Entry_140908B00* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_140908B00(*pFirst);
    return pDest;
}
inline unsigned long long* CopyRange(const unsigned long long* pFirst, const unsigned long long* pLast, unsigned long long* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) unsigned long long(*pFirst);
    return pDest;
}

template <class T>
struct Vector_140908B00
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;                  // 0x10

    Vector_140908B00(const Vector_140908B00& tOther) : pData(nullptr), nSize(0), nCapacity(0)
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

struct ControlBlock_140908B00
{
    void* pVtbl;                            // 0x00
    volatile long nUses;                    // 0x08
};

inline bool IncrementIfNonZero(ControlBlock_140908B00* pRep)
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
struct SharedPtr_140908B00
{
    void* pAllocator;                       // 0x00
    void* pObject;                          // 0x08
    ControlBlock_140908B00* pControl;       // 0x10

    SharedPtr_140908B00(const SharedPtr_140908B00& tOther) : pAllocator(tOther.pAllocator), pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (pControl && !IncrementIfNonZero(pControl))
            pObject = nullptr;
    }
};

struct Vec2_140908B00 { float x, y; };

struct Description_140908B00
{
    SharedPtr_140908B00 tOwner;                             // 0x000
    int n18;                                                // 0x018
    Vector_140908B00<Entry_140908A70> t20;                  // 0x020
    bool b38;                                               // 0x038
    Vector_140908B00<Entry_140908B00> t40;                  // 0x040
    bool b58;                                               // 0x058
    Vector_140908B00<Entry_1409088A0> t60;                  // 0x060
    bool b78;                                               // 0x078
    Vector_140908B00<Entry_140908770> t80;                  // 0x080
    bool b98;                                               // 0x098
    Vector_140908B00<unsigned long long> tA0;               // 0x0A0
    float aB8[16];                                          // 0x0B8
    short nF8;                                              // 0x0F8
    int aFC[4];                                             // 0x0FC
    int n10C;                                               // 0x10C
    int n110;                                               // 0x110
    Vec2_140908B00 t114;                                         // 0x114
    short n11C;                                             // 0x11C
    bool b11E;                                              // 0x11E
    bool b11F;                                              // 0x11F
    int n120;                                               // 0x120

    Description_140908B00(const Description_140908B00& tOther);
};

// Copies the description.
// 0x0000000140908B00
Description_140908B00::Description_140908B00(const Description_140908B00& tOther) = default;
