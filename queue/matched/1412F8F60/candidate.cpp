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
struct IMemory_1412F8F60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1412F8F60
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1412F8F60* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1412F8F60* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Count_1412F8F60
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
struct Shared_1412F8F60
{
    void* pObject;                          // 0x00
    Count_1412F8F60* pCount;                        // 0x08

    __forceinline Shared_1412F8F60() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_1412F8F60(void* p, Count_1412F8F60* n) : pObject(p), pCount(n) {}
    __forceinline Shared_1412F8F60(Shared_1412F8F60&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline Shared_1412F8F60& operator=(Shared_1412F8F60&& t)
    {
        Shared_1412F8F60 tNew(static_cast<Shared_1412F8F60&&>(t));
        *static_cast<void* volatile*>(&pObject) = tNew.pObject;
        Count_1412F8F60* const b = *static_cast<Count_1412F8F60* volatile*>(&pCount);
        pCount = tNew.pCount;
        tNew.pCount = b;
        return *this;
    }
    __forceinline ~Shared_1412F8F60()
    {
        Count_1412F8F60* const p = pCount;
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
typedef void* Entry_1412F8F60;

struct Vector_1412F8F60
{
    Entry_1412F8F60* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1412F8F60& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1412F8F60* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1412F8F60*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1412F8F60**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Entry_1412F8F60* p, Entry_1412F8F60* pEnd, Entry_1412F8F60* pTo)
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
            Entry_1412F8F60* const pNew = static_cast<Entry_1412F8F60*>(Allocate(nNew * sizeof(Entry_1412F8F60), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_1412F8F60& tValue);
};

__forceinline void Vector_1412F8F60::PushBack(const Entry_1412F8F60& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1412F8F60* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}

struct DefaultAllocator
{
    const void* const* pVtbl;               // 0x00
};
struct PoolTable_1412F8F60
{
    void* pSlot0;                           // 0x00
    void* (*pAllocate)(DefaultAllocator* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
extern DefaultAllocator* g_pAllocator;   // 0x0000000141E3F510
// iblis: differs the same global, seen through the types this unit names
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern const char g_000000014169B820[];   // 0x000000014169B820
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const void* const g_0000000141713CE8[];   // 0x0000000141713CE8
struct String_140C2E2D0;
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the same function, seen through the types this unit names
struct String_1412F8F60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aRoom[16];                         // 0x18

    __forceinline String_1412F8F60() { pData = aRoom; nSize = 0; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    __forceinline String_1412F8F60(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
    __forceinline String_1412F8F60& operator=(const String_1412F8F60& t) { sub_00000001400648B0(this, t.pData, t.nSize); return *this; }
    __forceinline ~String_1412F8F60()
    {
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Object_1412F8F60
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08
    String_1412F8F60 t10;                   // 0x10
    String_1412F8F60 t38;                   // 0x38

    __forceinline Object_1412F8F60(int) : pVtbl(g_0000000141713CE8), p08(nullptr) {}
};
struct Set_140077F70;
struct Map_140084B00;
struct Map_140B89240;
Set_140077F70* sub_00000001412AD8B0(Set_140077F70* pThis, const Set_140077F70* pOther);   // 0x00000001412AD8B0
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
String_1412F8F60* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
// iblis: differs the same function, seen through the types this unit names
struct Map_1412F8F60
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline Map_1412F8F60(const Map_1412F8F60& t) { sub_00000001412AD8B0(reinterpret_cast<Set_140077F70*>(this), reinterpret_cast<const Set_140077F70*>(&t)); }
    __forceinline ~Map_1412F8F60() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); }
    __forceinline String_1412F8F60& operator[](const String_1412F8F60& tKey) { return *sub_0000000140B89240(reinterpret_cast<Map_140B89240*>(this), reinterpret_cast<const String_140C2E2D0*>(&tKey)); }
};
struct Source_1412F8F60
{
    void* p00;                              // 0x00
    char aPad08[0x58];                      // 0x08
    Map_1412F8F60 tTexts;                   // 0x60
};
struct Counts_1412F8F60
{
    const void* const* pVtbl;               // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C

    __forceinline Counts_1412F8F60() : nUses(1), nWeaks(1) {}
};
struct Block_1412F8F60 : Counts_1412F8F60
{
    Object_1412F8F60 tObject;                       // 0x10

    __forceinline Block_1412F8F60() : tObject((pVtbl = (const void* const*)g_0000000141645AF8, memset(static_cast<void*>(&tObject), 0, sizeof(tObject)), 0)) {}
};
static __forceinline DefaultAllocator* Pool()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = (const void* const*)g_000000014169B820;
        g_pAllocator = &g_DefaultAllocator;
    }
    return g_pAllocator;
}
__forceinline void* operator new(size_t nSize, DefaultAllocator* pPool) noexcept
{
    void* (*const pAllocate)(DefaultAllocator*, unsigned long long, unsigned long long) = reinterpret_cast<const PoolTable_1412F8F60*>(pPool->pVtbl)->pAllocate;
    return pAllocate(pPool, nSize, 16);
}
static __forceinline Shared_1412F8F60 Make()
{
    Block_1412F8F60* const p = new (Pool()) Block_1412F8F60;
    return Shared_1412F8F60(&p->tObject, reinterpret_cast<Count_1412F8F60*>(p));
}
struct Owner_1412F8F60
{
    Vector_1412F8F60 tInOrder;                            // 0x00
    void* aByKey;                           // 0x18

    void Set(void* pKey, const Source_1412F8F60* pSource);
};
__declspec(noalias) Shared_1412F8F60* sub_0000000140CDAD00(void* pTable, void** ppKey);   // 0x0000000140CDAD00
// iblis: differs the same function, seen through the types this unit names

// 0x00000001412F8F60
void Owner_1412F8F60::Set(void* pKey, const Source_1412F8F60* pSource)
{
    Shared_1412F8F60* const pSlot = sub_0000000140CDAD00(&aByKey, &pKey);
    if (!pSlot->pObject)
    {
        *pSlot = Make();
        void* const pObject = pSlot->pObject;
        tInOrder.PushBack(pObject);
    }
    Object_1412F8F60* const pObject = static_cast<Object_1412F8F60*>(pSlot->pObject);
    Map_1412F8F60 tTexts(pSource->tTexts);
    pObject->p08 = pSource->p00;
    pObject->t10 = tTexts[String_1412F8F60("toon_name", 9)];
    pObject->t38 = tTexts[String_1412F8F60("guid", 4)];
}
