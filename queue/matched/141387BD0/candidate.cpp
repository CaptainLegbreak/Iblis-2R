// iblis: std:c++17
// finds the object for a key, making and listing it the first time, and fills it from a source
#include <new>
#include <cstring>
struct DeadText { char* pData; long long nCapacity; char aRoom[16]; __forceinline DeadText() : pData(aRoom), nCapacity(-1) {} __forceinline ~DeadText() { if (nCapacity >= 0) *reinterpret_cast<volatile char*>(pData) = 0; } };
struct DeadDtor { int n; __forceinline DeadDtor() : n(0) {} __forceinline ~DeadDtor() { if (n) *reinterpret_cast<volatile char*>(1) = 0; } };
static __forceinline int DeadZero(int n) { return n * 0; }
// non-original: a loop that vanishes; it only changes how often the optimizer goes round, which decides the order of operands
static __forceinline int VanishingLoop(int n)
{
    int nSum = 0;
    for (int i = 0; i < n; ++i)
        nSum += i;
    return nSum;
}
struct IMemory_141387BD0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_141387BD0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_141387BD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_141387BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Count_141387BD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_141387BD0
{
    void* pObject;                          // 0x00
    Count_141387BD0* pCount;                        // 0x08

    __forceinline Shared_141387BD0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_141387BD0(void* p, Count_141387BD0* n) : pObject(p), pCount(n) {}
    __forceinline Shared_141387BD0(Shared_141387BD0&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline Shared_141387BD0& operator=(Shared_141387BD0&& t)
    {
        Shared_141387BD0 tNew(static_cast<Shared_141387BD0&&>(t));
        *static_cast<void* volatile*>(&pObject) = tNew.pObject;
        Count_141387BD0* const b = *static_cast<Count_141387BD0* volatile*>(&pCount);
        pCount = tNew.pCount;
        tNew.pCount = b;
        return *this;
    }
    __forceinline ~Shared_141387BD0()
    {
        Count_141387BD0* const p = pCount;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            long nLeft = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1);
            nLeft -= 1;
            if (!nLeft)
                p->DeleteThis();
        }
    }
};
typedef void* Entry_141387BD0;

struct Vector_141387BD0
{
    Entry_141387BD0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_141387BD0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_141387BD0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_141387BD0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_141387BD0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_141387BD0* p, Entry_141387BD0* pEnd, Entry_141387BD0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            const unsigned long long nNew = nCapacity + (nCapacity + (nCapacity >> 1) >= nWanted ? nCapacity >> 1 : nWanted - nCapacity);
            nCapacity = nNew;
            Entry_141387BD0* const pNew = static_cast<Entry_141387BD0*>(Allocate(nNew * sizeof(Entry_141387BD0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_141387BD0& tValue);
};

__forceinline void Vector_141387BD0::PushBack(const Entry_141387BD0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_141387BD0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

struct Pool_141387BD0
{
    const void* const* pVtbl;               // 0x00
};
struct PoolTable_141387BD0
{
    void* pSlot0;                           // 0x00
    void* (*pAllocate)(Pool_141387BD0* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
extern Pool_141387BD0* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the same global, seen through the types this unit names
extern Pool_141387BD0 g_DefaultAllocator;   // 0x0000000141F2E6B8
// iblis: differs the same global, seen through the types this unit names
extern const void* const g_0000000141788AB8[];   // 0x0000000141788AB8
// iblis: differs the same global, seen through the types this unit names
extern const void* const g_00000001417320F0[];   // 0x00000001417320F0
// iblis: differs the same global, seen through the types this unit names
extern const void* const g_0000000141800E70[];   // 0x0000000141800E70
struct String_140CA9E50;
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the same function, seen through the types this unit names
struct String_141387BD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aRoom[16];                         // 0x18

    __forceinline String_141387BD0() { pData = aRoom; nSize = 0; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    __forceinline String_141387BD0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength); }
    __forceinline String_141387BD0& operator=(const String_141387BD0& t) { sub_0000000140069E00(this, t.pData, t.nSize); return *this; }
    __forceinline ~String_141387BD0()
    {
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Object_141387BD0
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08
    String_141387BD0 t10;                   // 0x10
    String_141387BD0 t38;                   // 0x38

    __forceinline Object_141387BD0(int) : pVtbl(g_0000000141800E70), p08(nullptr) {}
};
struct Set_140086D30;
struct Map_140095510;
struct Map_140C03CC0;
Set_140086D30* sub_0000000141334380(Set_140086D30* pThis, const Set_140086D30* pOther);   // 0x0000000141334380
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
String_141387BD0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0
// iblis: differs the same function, seen through the types this unit names
struct Map_141387BD0
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Map_141387BD0(const Map_141387BD0& t) { sub_0000000141334380(reinterpret_cast<Set_140086D30*>(this), reinterpret_cast<const Set_140086D30*>(&t)); }
    __forceinline ~Map_141387BD0() { sub_0000000140095510(reinterpret_cast<Map_140095510*>(this)); }
    __forceinline String_141387BD0& operator[](const String_141387BD0& tKey) { return *sub_0000000140C03CC0(reinterpret_cast<Map_140C03CC0*>(this), reinterpret_cast<const String_140CA9E50*>(&tKey)); }
};
struct Source_141387BD0
{
    void* p00;                              // 0x00
    char aPad08[0x58];                      // 0x08
    Map_141387BD0 tTexts;                   // 0x60
};
extern const char g_00000001417F8990[];   // 0x00000001417F8990
extern const char g_00000001417F89AC[];   // 0x00000001417F89AC
struct Counts_141387BD0
{
    const void* const* pVtbl;               // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline Counts_141387BD0() : nUses(1), nWeaks(1) {}
};
struct Block_141387BD0 : Counts_141387BD0
{
    Object_141387BD0 tObject;                       // 0x10

    __forceinline Block_141387BD0() : tObject((pVtbl = g_00000001417320F0, memset(static_cast<void*>(&tObject), 0, sizeof(tObject)), 0)) {}
};
static __forceinline Pool_141387BD0* Pool()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = &g_DefaultAllocator;
    }
    return g_pAllocator;
}
__forceinline void* operator new(size_t nSize, Pool_141387BD0* pPool) noexcept
{
    void* (*const pAllocate)(Pool_141387BD0*, unsigned long long, unsigned long long) = reinterpret_cast<const PoolTable_141387BD0*>(pPool->pVtbl)->pAllocate;
    return pAllocate(pPool, nSize, 16);
}
static __forceinline Shared_141387BD0 Make()
{
    Block_141387BD0* const p = new (Pool()) Block_141387BD0;
    return Shared_141387BD0(&p->tObject, reinterpret_cast<Count_141387BD0*>(p));
}
struct Owner_141387BD0
{
    Vector_141387BD0 tInOrder;                            // 0x00
    void* aByKey;                           // 0x18

    void Set(void* pKey, const Source_141387BD0* pSource);
};
__declspec(noalias) Shared_141387BD0* sub_0000000140D5EF60(void* pTable, void** ppKey);   // 0x0000000140D5EF60
// iblis: differs the same function, seen through the types this unit names

// 0x0000000141387BD0
void Owner_141387BD0::Set(void* pKey, const Source_141387BD0* pSource)
{
    Shared_141387BD0* const pSlot = sub_0000000140D5EF60(&aByKey, &pKey);
    if (!pSlot->pObject)
    {
        *pSlot = Make();
        void* const pObject = pSlot->pObject;
        tInOrder.PushBack(pObject);
    }
    Object_141387BD0* const pObject = static_cast<Object_141387BD0*>(pSlot->pObject);
    Map_141387BD0 tTexts(pSource->tTexts);
    pObject->p08 = pSource->p00;
    pObject->t10 = tTexts[String_141387BD0(g_00000001417F8990, 9)];
    pObject->t38 = tTexts[String_141387BD0(g_00000001417F89AC, 4)];
}
