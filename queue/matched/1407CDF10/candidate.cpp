// iblis: std:c++17
// find a sound bank entry by name and hand out its object, starting the load of its file the first time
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

extern void* g_000000014166BCB0[];   // 0x000000014166BCB0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_1407CDF10
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1407CDF10
{
    unsigned long long aWords[10];

    Function_1407CDF10(int nMode, unsigned int nHash)
    {
        struct Capture { int nMode; unsigned int nHash; } t;
        t.nMode = nMode;
        t.nHash = nHash;
        *reinterpret_cast<Capture*>(&aWords[1]) = t;
        aWords[0] = (unsigned long long)g_000000014166BCB0;
    }
    ~Function_1407CDF10()
    {
        Handler_1407CDF10* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1407CDF10*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1407CDF10*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

class RefCount_00000001407D5F40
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
struct Handle_1407CDF10
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1407CDF10(const Handle_1407CDF10& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1407CDF10()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001407D5F40* pCount = pRefCount;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Request_1407CDF10;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_1407CDF10 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_1407CDF10& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_1407CDF10 LoadNow(const Request_1407CDF10& tRequest, int nMode = 0)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_1407CDF10
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1407CDF10 tOnLoaded;           // 0xC0

    Request_1407CDF10(const char* t, int nMode, unsigned int nHash) : sPath(t), tOnLoaded(nMode, nHash) { nPriority = 100; }
};

unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
static inline unsigned char ToLower_1407CDF10(unsigned char c)
{
    return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}
__forceinline unsigned int HashText_1407CDF10(const char* szText)
{
    unsigned char c = (unsigned char)*szText;
    unsigned int nHash = 0x811C9DC5;
    if (c)
    {
        unsigned char nLower = ToLower_1407CDF10(c);
        nHash = sub_00000001400C5D90(szText + 1, (nHash ^ nLower) * 0x1000193);
    }
    return nHash;
}

struct Entry_1407CDF10
{
    unsigned int nHash;                     // 0x00
    int nPad04;
    void* pPad08;
    char aValue[0x30];                      // 0x10
};
struct Span_1407CDF10
{
    Entry_1407CDF10* pData;
    unsigned long long nSize;
};
__forceinline Entry_1407CDF10* FindIn(Span_1407CDF10 t, unsigned int nHash)
{
    Entry_1407CDF10* pFirst = t.pData;
    Entry_1407CDF10* pEnd = &t.pData[t.nSize];
    Entry_1407CDF10* pLast = &t.pData[t.nSize];
    while (pFirst != pLast)
    {
        Entry_1407CDF10* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nHash < nHash)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pFirst != pEnd)
        pFirst = nHash >= pFirst->nHash ? pFirst : pEnd;
    return pFirst;
}

// A sorted array used as a map.
struct Array_14152C3D0
{
    Entry_1407CDF10* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1407CDF10* End() { return pData + nSize; }
    __forceinline Entry_1407CDF10* Find(unsigned int nHash) { const Span_1407CDF10 t = { pData, nSize }; return FindIn(t, nHash); }
};

extern Array_14152C3D0 g_0000000141D5BF48;   // 0x0000000141D5BF48

struct Object_1407CDF10
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
};
void sub_00000001407CFAC0(int nHash);   // 0x00000001407CFAC0
void sub_00000001407CE280(void* pData, const void* pValue);   // 0x00000001407CE280

struct ObjectRef_1407CDF10
{
    Object_1407CDF10* p;

    __forceinline ObjectRef_1407CDF10(const ObjectRef_1407CDF10& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers, 1);
    }
    __forceinline ObjectRef_1407CDF10(Object_1407CDF10* q) : p(q) {}
    __forceinline ~ObjectRef_1407CDF10()
    {
        if (p)
            sub_00000001407CFAC0(p->nHash);
    }
};
struct Acquired_1407CDF10
{
    ObjectRef_1407CDF10 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
__declspec(noalias) Acquired_1407CDF10 sub_00000001407CF3C0(const char* pName);   // 0x00000001407CF3C0

// 0x00000001407CDF10
ObjectRef_1407CDF10 sub_00000001407CDF10(const char* pName, int nMode)
{
    const unsigned int nHash = HashText_1407CDF10(pName);
    Entry_1407CDF10* const pEntry = g_0000000141D5BF48.Find(nHash);
    if (pEntry == g_0000000141D5BF48.pData + g_0000000141D5BF48.nSize)
        return ObjectRef_1407CDF10(nullptr);
    const Acquired_1407CDF10 tAcquired = sub_00000001407CF3C0(pName);
    Object_1407CDF10* const pObject = tAcquired.tObject.p;
    char* const pData = pObject->aData;
    if (tAcquired.bKnown)
        return tAcquired.tObject;
    _InterlockedExchangeAdd(&pObject->nUsers, -1);
    sub_00000001407CE280(pData, pEntry->aValue);
    Request_1407CDF10 tRequest(pName, nMode, nHash);
    GetLoader()->LoadNow(tRequest, nMode);
    return tAcquired.tObject;
}
