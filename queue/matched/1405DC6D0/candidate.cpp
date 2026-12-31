// iblis: std:c++17
#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A shared object's reference counts.
struct RefCount_1405DEEA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

// A reference that keeps its object only if it is still alive when copied.
struct Entry_1405DEEA0
{
    void* pObject;                          // 0x00
    RefCount_1405DEEA0* pRep;               // 0x08

    __forceinline Entry_1405DEEA0(const Entry_1405DEEA0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    __forceinline Entry_1405DEEA0(Entry_1405DEEA0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Entry_1405DEEA0()
    {
        if (RefCount_1405DEEA0* p = pRep)
            p->Decref();
    }
};

struct Vector_141527AB0
{
    Entry_1405DEEA0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;      // 0x10
            unsigned long long bNotOwned : 1;
        };
        long long nWord;                    // the same word: negative when the data is not owned
    };

    __forceinline Entry_1405DEEA0& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nGrown = nCapacity + (nCapacity >> 1);
            const unsigned long long& nMax = nGrown >= nRequired ? nGrown : nRequired;
            unsigned long long nNew = nMax;
            nCapacity = nNew;
            Entry_1405DEEA0* pNew = (Entry_1405DEEA0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1405DEEA0), 0x10);
            Entry_1405DEEA0* pOut = pNew;
            Entry_1405DEEA0* pEnd = pData + nSize;
            for (Entry_1405DEEA0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1405DEEA0(static_cast<Entry_1405DEEA0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1405DEEA0* p = pData; p != pEnd; ++p)
                p->~Entry_1405DEEA0();
            if (nWord >= 0)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_1405DEEA0& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Entry_1405DEEA0* pTo = pData + nSize;
        if (nIndex < nSize)
            new (pTo) Entry_1405DEEA0(static_cast<const Entry_1405DEEA0&>(pData[nIndex]));
        else
            new (pTo) Entry_1405DEEA0(tValue);
        ++nSize;
    }
};
extern Vector_141527AB0 g_0000000141D39D20;   // 0x0000000141D39D20

// The verified body of 0x1405DEEA0, kept in this unit so that the compiler sees which registers it leaves alone:
// appends an element, which may be one of the vector's own, to the one vector every caller uses.
// 0x00000001405DEEA0
static __declspec(noinline) void PushBack_1405DEEA0(Vector_141527AB0* pVector, const Entry_1405DEEA0& tValue)
{
    g_0000000141D39D20.PushBack(tValue);
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern SRWLOCK g_0000000141E07690;   // 0x0000000141E07690
struct Lock_1405DC6D0
{
    _RTL_SRWLOCK tLock;
    void Acquire() { AcquireSRWLockExclusive(&tLock); }
    Lock_1405DC6D0() { InitializeSRWLock(&tLock); }
};
struct Two_1405DC6D0 { void* a; void* b; Two_1405DC6D0() : a(nullptr), b(nullptr) {} };
struct Sound_1405DC6D0
{
    void SetKind(int n) { nKind = n; }
    Lock_1405DC6D0 tFirst;                         // 0x00
    Lock_1405DC6D0 tSecond;                        // 0x08
    Two_1405DC6D0 t10;
    int n20 = 0; float f24 = 1.0f; float f28 = 0.5f; float f2C = 1.0f;
    float p30[3] = {}; bool b3C = false;
    int n40 = 0; int n44 = 1; int n48 = 0; int n4C = 0;
    float f50 = 1.0f; float f54 = 0.0f; int n58;
    bool b5C = false; int nKind = 0; bool b64 = false; bool b65 = false; int n68 = 0;
};
extern void* g_000000014164FF68[];   // 0x000000014164FF68
struct RefCount_1405DC6D0
{
    void* pVtbl;                            // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    union { Sound_1405DC6D0 tSound; };             // 0x10

    RefCount_1405DC6D0() : nUses(1), nWeaks(1) { pVtbl = g_000000014164FF68; ::new (static_cast<void*>(&tSound)) Sound_1405DC6D0(); }
};
struct SoundRef_1405DC6D0
{
    Sound_1405DC6D0* pObject;                      // 0x00
    RefCount_1405DC6D0* pRefCount;                 // 0x08
};
inline void* AllocateSound() { return GetAllocator()->Allocate(0x80, 0x10); }
struct SharedB_1405DC6D0 : SoundRef_1405DC6D0 { SharedB_1405DC6D0() { pObject = nullptr; pRefCount = nullptr; } void Set(Sound_1405DC6D0* a, RefCount_1405DC6D0* b) { pObject = a; pRefCount = b; } };
inline SharedB_1405DC6D0 MakeB() { void* pMemory = AllocateSound(); RefCount_1405DC6D0* p = pMemory ? ::new (pMemory) RefCount_1405DC6D0() : nullptr; SharedB_1405DC6D0 t; t.Set(&p->tSound, p); return t; }

inline void LockIt(_RTL_SRWLOCK& t) { AcquireSRWLockExclusive(&t); }

// Makes a sound of a kind and adds it to the list of all.
// 0x00000001405DC6D0
SoundRef_1405DC6D0* sub_00000001405DC6D0(SoundRef_1405DC6D0* pResult, int nKind)
{
    SharedB_1405DC6D0 t = MakeB();
    Sound_1405DC6D0* const pSound = t.pObject; pSound->nKind = nKind;
    LockIt(g_0000000141E07690);
    PushBack_1405DEEA0(&g_0000000141D39D20, reinterpret_cast<const Entry_1405DEEA0&>(t));
    pResult->pObject = t.pObject;
    pResult->pRefCount = t.pRefCount;
    ReleaseSRWLockExclusive(&g_0000000141E07690);
    return pResult;
}
