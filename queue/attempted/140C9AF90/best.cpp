// iblis: std:c++17
// empty the cel cache, put its nodes on the free list and ask for the cel headers
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8, _InterlockedExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

extern void* g_0000000141793620[];   // 0x0000000141793620

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140C9AF90
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140C9AF90
{
    unsigned long long aWords[10];

    Function_140C9AF90()
    {
        aWords[0] = (unsigned long long)g_0000000141793620;
    }
    ~Function_140C9AF90()
    {
        Handler_140C9AF90* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140C9AF90*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140C9AF90*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrefNz()
    {
        _ReadWriteBarrier();                // an atomic load
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

// A shared reference to a resource; a copy is taken only while the resource is still alive.
struct Handle_140C9AF90
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140C9AF90(const Handle_140C9AF90& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140C9AF90()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_0000000140847080* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_140C9AF90;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_140C9AF90 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_140C9AF90& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_140C9AF90 LoadNow(const Request_140C9AF90& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
void* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(sub_00000001407B9990()); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_140C9AF90
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140C9AF90 tOnLoaded;           // 0xC0

    Request_140C9AF90(const char* t) : sPath(t) { nPriority = 0; }
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct Node_140C9AF90
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRep;        // 0x08
    int nSize;                              // 0x10
    void* pBuffer;                          // 0x18
    unsigned int nFlags;                    // 0x20
    long long nQueuedTick;                  // 0x28
    Node_140C9AF90* pNext;                        // 0x30
    Node_140C9AF90* pPrev;                        // 0x38

    __forceinline void Reset()
    {
        RefCount_0000000140847080* const p = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                p->DeleteThis();
        }
        nSize = 0;
        pBuffer = nullptr;
    }
};
struct alignas(16) Ends_140C9AF90
{
    Node_140C9AF90* pFirst;                       // 0x00
    Node_140C9AF90* pLast;                        // 0x08
};

// The cel cache: how much it may hold and holds, its nodes, the lists they are on and what frees a cel.
struct alignas(16) Sizes_140C9AF90
{
    int nLimit;                             // 0x00
    int nHeld;                              // 0x04
    int nUsed;                              // 0x08
};
struct Cache_140C9AF90
{
    Node_140C9AF90* sub_0000000140C9E8F0(Node_140C9AF90* pNode, int bByTime);   // 0x0000000140C9E8F0
};
extern Sizes_140C9AF90 g_0000000141E5ADA0;   // 0x0000000141E5ADA0
extern Node_140C9AF90 g_0000000141E5ADB0[5120];   // 0x0000000141E5ADB0
extern Ends_140C9AF90 g_0000000141EAADB0;   // 0x0000000141EAADB0
extern Ends_140C9AF90 g_0000000141EAADC0;   // 0x0000000141EAADC0
extern Ends_140C9AF90 g_0000000141EAADD0;   // 0x0000000141EAADD0
extern void (*g_0000000141EAADE0)(void*);   // 0x0000000141EAADE0
extern _RTL_SRWLOCK g_0000000141EAADE8;   // 0x0000000141EAADE8
extern void* g_0000000141EAADF0;   // 0x0000000141EAADF0
extern char g_0000000141EAADF8;   // 0x0000000141EAADF8
extern char g_0000000141E5AD98;   // 0x0000000141E5AD98
extern char g_0000000141F40E40[0x18000];   // 0x0000000141F40E40
void sub_0000000140C9F6C0();   // 0x0000000140C9F6C0
void sub_0000000140C9F250();   // 0x0000000140C9F250
void sub_0000000140C9AF60(void* p);   // 0x0000000140C9AF60

__forceinline bool Load(const char& b)
{
    const char bValue = b;
    _ReadWriteBarrier();                    // an atomic load
    return bValue != 0;
}

// 0x0000000140C9AF90
void sub_0000000140C9AF90()
{
    sub_0000000140C9F6C0();
    Cache_140C9AF90* pUnused;
    if (Load(g_0000000141EAADF8))
    {
        _InterlockedExchange8(&g_0000000141EAADF8, 0);
        while (g_0000000141E5ADA0.nUsed != 0)
        {
            if (!pUnused->sub_0000000140C9E8F0(nullptr, 1))
                break;
        }
        g_0000000141EAADF0 = nullptr;
    }
    memset(g_0000000141F40E40, 0, sizeof(g_0000000141F40E40));
    g_0000000141E5ADA0.nLimit = 0x8000000;
    g_0000000141E5ADA0.nHeld = 0;
    g_0000000141EAADE0 = sub_0000000140C9AF60;
    for (int i = 0; i < 5120; ++i)
    {
        Node_140C9AF90& r = g_0000000141E5ADB0[i];
        if (i < 5119)
            r.pNext = &g_0000000141E5ADB0[i + 1];
        if (i > 0)
            r.pPrev = &g_0000000141E5ADB0[i - 1];
        r.Reset();
    }
    g_0000000141E5ADA0.nUsed = 0;
    g_0000000141EAADB0.pFirst = nullptr;
    g_0000000141EAADB0.pLast = nullptr;
    g_0000000141EAADC0.pFirst = nullptr;
    g_0000000141EAADC0.pLast = nullptr;
    g_0000000141EAADD0.pLast = &g_0000000141E5ADB0[5119];
    g_0000000141EAADD0.pFirst = &g_0000000141E5ADB0[0];
    g_0000000141EAADF0 = nullptr;
    InitializeSRWLock(&g_0000000141EAADE8);
    _InterlockedExchange8(&g_0000000141EAADF8, 1);
    sub_0000000140C9F250();
    Request_140C9AF90 tRequest("data/global/celheaders.dcx");
    _InterlockedExchange8(&g_0000000141E5AD98, 1);
    GetLoader()->LoadNow(tRequest, 1);
}
