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

extern void* g_0000000141758E48[];   // 0x0000000141758E48

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_14083F070
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14083F070
{
    unsigned long long aWords[10];

    Function_14083F070(int nMode, unsigned int nHash)
    {
        struct Capture { int nMode; unsigned int nHash; } t;
        t.nMode = nMode;
        t.nHash = nHash;
        *reinterpret_cast<Capture*>(&aWords[1]) = t;
        aWords[0] = (unsigned long long)g_0000000141758E48;
    }
    ~Function_14083F070()
    {
        Handler_14083F070* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14083F070*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14083F070*>(this);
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
struct Handle_14083F070
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_14083F070(const Handle_14083F070& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_14083F070()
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

struct Request_14083F070;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_14083F070 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_14083F070& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_14083F070 LoadNow(const Request_14083F070& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14083F070
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14083F070 tOnLoaded;           // 0xC0

    Request_14083F070(const char* t, int nMode, unsigned int nHash) : sPath(t), tOnLoaded(nMode, nHash) { nPriority = 100; }
};

unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
static inline unsigned char ToLower_14083F070(unsigned char c)
{
    return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}
__forceinline unsigned int HashText_14083F070(const char* szText)
{
    unsigned char c = (unsigned char)*szText;
    unsigned int nHash = 0x811C9DC5;
    if (c)
    {
        unsigned char nLower = ToLower_14083F070(c);
        nHash = sub_00000001400DD590(szText + 1, (nHash ^ nLower) * 0x1000193);
    }
    return nHash;
}

struct Entry_14083F070
{
    unsigned int nHash;                     // 0x00
    int nPad04;
    void* pPad08;
    char aValue[0x30];                      // 0x10
};
struct Span_14083F070
{
    Entry_14083F070* pData;
    unsigned long long nSize;
};
__forceinline Entry_14083F070* FindIn(Span_14083F070 t, unsigned int nHash)
{
    Entry_14083F070* pFirst = t.pData;
    Entry_14083F070* pEnd = &t.pData[t.nSize];
    Entry_14083F070* pLast = &t.pData[t.nSize];
    while (pFirst != pLast)
    {
        Entry_14083F070* pMiddle = pFirst + (pLast - pFirst) / 2;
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
struct Entries_14083F070
{
    Entry_14083F070* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_14083F070* End() { return pData + nSize; }
    __forceinline Entry_14083F070* Find(unsigned int nHash) { const Span_14083F070 t = { pData, nSize }; return FindIn(t, nHash); }
};

extern Entries_14083F070 g_0000000141E4B1F8;   // 0x0000000141E4B1F8
// iblis: differs the same global, seen through the types this unit names

struct Object_14083F070
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
};
void sub_0000000140840C20(int nHash);   // 0x0000000140840C20
void sub_000000014083F3E0(void* pData, const void* pValue);   // 0x000000014083F3E0

struct ObjectRef_14083F070
{
    Object_14083F070* p;

    __forceinline ObjectRef_14083F070(const ObjectRef_14083F070& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers, 1);
    }
    __forceinline ObjectRef_14083F070(Object_14083F070* q) : p(q) {}
    __forceinline ~ObjectRef_14083F070()
    {
        if (p)
            sub_0000000140840C20(p->nHash);
    }
};
struct Acquired_14083F070
{
    ObjectRef_14083F070 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
__declspec(noalias) Acquired_14083F070 sub_0000000140840520(const char* pName);   // 0x0000000140840520

// 0x000000014083F070
ObjectRef_14083F070 sub_000000014083F070(const char* pName, int nMode)
{
    const unsigned int nHash = HashText_14083F070(pName);
    Entry_14083F070* const pEntry = g_0000000141E4B1F8.Find(nHash);
    if (pEntry == g_0000000141E4B1F8.pData + g_0000000141E4B1F8.nSize)
        return ObjectRef_14083F070(nullptr);
    const Acquired_14083F070 tAcquired = sub_0000000140840520(pName);
    Object_14083F070* const pObject = tAcquired.tObject.p;
    char* const pData = pObject->aData;
    if (tAcquired.bKnown)
        return tAcquired.tObject;
    _InterlockedExchangeAdd(&pObject->nUsers, -1);
    sub_000000014083F3E0(pData, pEntry->aValue);
    Request_14083F070 tRequest(pName, nMode, nHash);
    GetLoader()->LoadNow(tRequest, nMode);
    return tAcquired.tObject;
}
