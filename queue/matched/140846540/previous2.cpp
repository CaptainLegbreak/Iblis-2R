// iblis: std:c++17
// a sound bank's stream: when the path's stem names a known bank, load its .pak first and the stream once that is done
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
extern "C" long long __iso_volatile_load64(const volatile long long*);
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange)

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
struct String_140846540
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18
};
String_140846540* sub_0000000140111C30(String_140846540* pString, const String_140846540* pOther);   // 0x0000000140111C30
// iblis: differs the same function, seen through the types this unit names
struct Text_140846540 : String_140846540
{
    Text_140846540(const char* pText);     // 0x0000000140069D50
    ~Text_140846540()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140846540
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140846540
{
    unsigned long long aWords[9];

    void Clear()
    {
        Handler_140846540* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140846540*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140846540*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
Function_140846540* sub_000000014057C900(Function_140846540* pThis, const Function_140846540* pOther);   // 0x000000014057C900
// iblis: differs the same function, seen through the types this unit names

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
struct Handle_140846540
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140846540() : pObject(nullptr), pRefCount(nullptr) {}
    Handle_140846540(const Handle_140846540& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
        __forceinline ~Handle_140846540()
    {
        RefCount_0000000140847080* const pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

Handle_140846540* OwnedPair_14057DE10(Handle_140846540* pTo, Handle_140846540* pFrom);   // 0x0000000140097000
// iblis: differs the same function, seen through the types this unit names

struct Request_140846540;
void sub_0000000140066270(Request_140846540* pThis);   // 0x0000000140066270
// iblis: differs the same function, seen through the types this unit names

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_140846540
{
    String_140846540 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140846540 tOnLoaded;           // 0xC0

    __forceinline Request_140846540(const Request_140846540& t)
    {
        sub_0000000140111C30(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014057C900(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~Request_140846540() { sub_0000000140066270(this); }
};

// What runs once the bank's file is loaded: load the stream itself.
struct Closure_140846540
{
    Request_140846540 tRequest;             // 0x000
    Handle_140846540 tResult;               // 0x108
    unsigned int nHash;                     // 0x118

    __forceinline Closure_140846540(const Request_140846540& t, const Handle_140846540& r, unsigned int h) : tRequest(t), tResult(r), nHash(h) {}
};
struct ClosureCopy_140846540
{
    unsigned long long aData[0x24];

    ClosureCopy_140846540(const Closure_140846540& t);                                    // 0x0000000140591720
    ~ClosureCopy_140846540();                                                              // 0x0000000140847080
};
void* sub_00000001405ADE80(void* pThis, ClosureCopy_140846540* pOther);   // 0x00000001405ADE80
// iblis: differs the same function, seen through the types this unit names
struct Bound_140846540
{
    int nMode;                              // 0x00
    ClosureCopy_140846540 tCall;            // 0x08

    Bound_140846540(int n, const Closure_140846540& t) : nMode(n), tCall(t) {}
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141758EA0[];   // 0x0000000141758EA0
struct Holder_140846540
{
    void** pTable;                          // 0x000
    int nMode;                              // 0x008
    unsigned long long aCall[0x24];         // 0x010

    __forceinline Holder_140846540(Bound_140846540& t)
    {
        pTable = g_0000000141717548;
        nMode = t.nMode;
        sub_00000001405ADE80(aCall, &t.tCall);
        pTable = g_0000000141758EA0;
    }
};

struct LoadRequest_140846540
{
    Text_140846540 sPath;                   // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140846540 tOnLoaded;           // 0xC0

    __forceinline LoadRequest_140846540(const char* t) : sPath(t)
    {
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
    __forceinline ~LoadRequest_140846540() { tOnLoaded.Clear(); }
    __forceinline void OnLoaded(Bound_140846540& t)
    {
        tOnLoaded.Clear();
        void* const pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Holder_140846540), 16);
        if (pMemory != &tOnLoaded)
            tOnLoaded.aWords[0] = (unsigned long long)pMemory | 1;
        ::new (pMemory) Holder_140846540(t);
    }
};

// The same reference as the loader hands it out.
struct Resource_1407B9E10
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Resource_1407B9E10(const Resource_1407B9E10& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Resource_1407B9E10()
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

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Resource_1407B9E10 tResource;           // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const LoadRequest_140846540& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Resource_1407B9E10 LoadNow(const LoadRequest_140846540& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
static inline unsigned char ToLower_140846540(int c)
{
    return (unsigned char)((unsigned int)(c - 'A') <= 25 ? c + 32 : c);
}
__forceinline unsigned int HashText_140846540(const char* szText)
{
    return *szText ? sub_00000001400DD590(szText + 1, (0x811C9DC5 ^ ToLower_140846540(*szText)) * 0x1000193) : 0x811C9DC5;
}
void sub_0000000140BC70F0(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140BC70F0

// Where a file name's extension starts, or its end when it has none; a leading dot is part of the name.
__forceinline const char* FindExtension_140846540(const char* szPath)
{
    const char* p = szPath;
    const char* pDot = nullptr;
    bool bStart = true;
    while (*p)
    {
        if (*p == '/' || *p == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*p == '.' && !bStart)
            pDot = p;
        else
            bStart = false;
        ++p;
    }
    return pDot ? pDot : p;
}

struct Item_140846540
{
    const char* szName;                     // 0x00
    char pad08[0xB4];
    unsigned char nKind;                    // 0xBC
};
struct Entry_140846540
{
    unsigned int nHash;                     // 0x00
    int nPad04;
    bool bFirst;                            // 0x08
    char pad09[7];
    char aValue[0x18];                      // 0x10
    Item_140846540* pItems;                 // 0x28
    unsigned long long nItems;              // 0x30
    unsigned long long n38;                 // 0x38
};
struct Span_140846540
{
    Entry_140846540* pData;
    unsigned long long nSize;
};
__forceinline Entry_140846540* FindIn(Span_140846540 t, unsigned int nHash)
{
    Entry_140846540* pFirst = t.pData;
    Entry_140846540* pEnd = &t.pData[t.nSize];
    Entry_140846540* pLast = &t.pData[t.nSize];
    while (pFirst != pLast)
    {
        Entry_140846540* pMiddle = pFirst + (pLast - pFirst) / 2;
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
struct Entries_140846540
{
    Entry_140846540* pData;                // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Entry_140846540* Find(unsigned int nHash) { const Span_140846540 t = { pData, nSize }; return FindIn(t, nHash); }
};
extern Entries_140846540 g_0000000141E4B1F8;   // 0x0000000141E4B1F8
// iblis: differs the same global, seen through the types this unit names

struct ObjectRef_140846540;
struct Children_140846540
{
    void* aData[3];

    void PushBack(const ObjectRef_140846540& tItem);   // 0x000000014059E140
};
struct Object_140846540
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
    Children_140846540 tChildren;           // 0xE40
    unsigned char nKind;                    // 0xE58
};
void sub_0000000140840C20(int nHash);   // 0x0000000140840C20
void sub_000000014083F3E0(void* pData, const void* pValue);   // 0x000000014083F3E0

struct ObjectRef_140846540
{
    Object_140846540* p;

    ObjectRef_140846540(const ObjectRef_140846540& t);
    __forceinline Object_140846540* Get() const { return reinterpret_cast<Object_140846540*>(__iso_volatile_load64(reinterpret_cast<const volatile long long*>(&p))); }
    __forceinline Object_140846540* operator->() const { return Get(); }
    __forceinline ~ObjectRef_140846540()
    {
        if (Object_140846540* const q = Get())
            sub_0000000140840C20(q->nHash);
    }
};
struct Acquired_140846540
{
    ObjectRef_140846540 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
Acquired_140846540 sub_0000000140840520(const char* pName);   // 0x0000000140840520
ObjectRef_140846540 sub_000000014083F070(const char* pName, int nMode);   // 0x000000014083F070

struct Settings_14085BA30
{
    char pad0[0x16098];
    unsigned char nFirstKind;               // 0x16098
    unsigned char nSecondKind;              // 0x16099
};
Settings_14085BA30* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the same function, seen through the types this unit names

struct Found_1405F7240
{
    Handle_140846540 tResource;             // 0x00
    bool bKnown;                            // 0x10
};
Found_1405F7240 sub_00000001405F7240(Request_140846540 tRequest);   // 0x00000001405F7240
Handle_140846540 sub_00000001405F66B0(Request_140846540 tRequest, int nMode);   // 0x00000001405F66B0

// 0x0000000140846540
Handle_140846540 sub_0000000140846540(Request_140846540 tRequest, int nMode)
{
    Handle_140846540 tResult;
    if (tRequest.sPath.nSize != 0)
    {
        const char* const szPath = tRequest.sPath.pData;
        char szPak[0x9B];
        sub_0000000140BC70F0(szPak, sizeof(szPak), szPath, FindExtension_140846540(szPath) - szPath, "pak");
        const unsigned int nHash = HashText_140846540(szPak);
        Entry_140846540* const pEntry = g_0000000141E4B1F8.Find(nHash);
        if (pEntry != g_0000000141E4B1F8.pData + g_0000000141E4B1F8.nSize)
        {
            const Acquired_140846540 tAcquired = sub_0000000140840520(tRequest.sPath.pData);
            Object_140846540* const pObject = tAcquired.tObject.p;
            if (!tAcquired.bKnown)
            {
                if (pEntry->nItems > 0)
                {
                    const unsigned char nKind = pEntry->bFirst ? sub_000000014085BA30()->nFirstKind : sub_000000014085BA30()->nSecondKind;
                    const Item_140846540* pFound = nullptr;
                    for (const Item_140846540 *p = pEntry->pItems, *pEnd = p + pEntry->nItems; p != pEnd; ++p)
                    {
                        if (p->nKind == nKind)
                            pFound = p;
                    }
                    if (pFound)
                    {
                        const ObjectRef_140846540 tChild = sub_000000014083F070(pFound->szName, nMode);
                        Object_140846540* const pChild = tChild.Get();
                        Object_140846540* const pParent = tAcquired.tObject.Get();
                        pChild->nKind = nKind;
                        pParent->tChildren.PushBack(tChild);
                    }
                }
                sub_000000014083F3E0(pObject->aData, pEntry->aValue);
                OwnedPair_14057DE10(&tResult, &sub_00000001405F7240(tRequest).tResource);
                LoadRequest_140846540 tLoad(szPak);
                const Closure_140846540 tStart(tRequest, tResult, nHash);
                {
                    Bound_140846540 tBound(nMode, tStart);
                    tLoad.OnLoaded(tBound);
                }
                GetLoader()->LoadNow(tLoad, nMode);
            }
        }
    }
    if (!tResult.pObject)
        OwnedPair_14057DE10(&tResult, &sub_00000001405F66B0(tRequest, nMode));
    return tResult;
}
