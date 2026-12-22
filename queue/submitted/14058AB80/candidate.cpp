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
struct String_14058AB80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18
};
String_14058AB80* sub_0000000140111C30(String_14058AB80* pString, const String_14058AB80* pOther);   // 0x0000000140111C30
// iblis: differs the same function, seen through the types this unit names
struct Text_14058AB80 : String_14058AB80
{
    Text_14058AB80(const char* pText);     // 0x0000000140069D50
    ~Text_14058AB80()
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
struct Handler_14058AB80
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14058AB80
{
    unsigned long long aWords[9];

    void Clear()
    {
        Handler_14058AB80* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14058AB80*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14058AB80*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
Function_14058AB80* sub_000000014057C900(Function_14058AB80* pThis, const Function_14058AB80* pOther);   // 0x000000014057C900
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
struct Handle_14058AB80
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_14058AB80() : pObject(nullptr), pRefCount(nullptr) {}
    Handle_14058AB80(const Handle_14058AB80& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
        __forceinline ~Handle_14058AB80()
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

Handle_14058AB80* OwnedPair_14057DE10(Handle_14058AB80* pTo, Handle_14058AB80* pFrom);   // 0x0000000140097000
// iblis: differs the same function, seen through the types this unit names

struct Request_14058AB80;
void sub_0000000140066270(Request_14058AB80* pThis);   // 0x0000000140066270
// iblis: differs the same function, seen through the types this unit names

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14058AB80
{
    String_14058AB80 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14058AB80 tOnLoaded;           // 0xC0

    __forceinline Request_14058AB80(const Request_14058AB80& t)
    {
        sub_0000000140111C30(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014057C900(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~Request_14058AB80() { sub_0000000140066270(this); }
};

// What runs once the bank's file is loaded: load the stream itself.
struct Closure_14058AB80
{
    Request_14058AB80 tRequest;             // 0x000
    Handle_14058AB80 tResult;               // 0x108
    unsigned int nHash;                     // 0x118
    int nChannel;                           // 0x11C

    __forceinline Closure_14058AB80(const Request_14058AB80& t, const Handle_14058AB80& r, unsigned int h, int n) : tRequest(t), tResult(r), nHash(h), nChannel(n) {}
};
struct ClosureCopy_14058AB80
{
    unsigned long long aData[0x24];

    ClosureCopy_14058AB80(const Closure_14058AB80& t);                                    // 0x000000014058B680
    __forceinline ~ClosureCopy_14058AB80()
    {
        reinterpret_cast<Handle_14058AB80*>(&aData[0x21])->~Handle_14058AB80();
        sub_0000000140066270(reinterpret_cast<Request_14058AB80*>(this));
    }
};
struct Object_1405ACAC0
{
    unsigned long long aData[0x24];

    Object_1405ACAC0(Object_1405ACAC0&& other);   // 0x00000001405ACAC0
};
struct Bound_14058AB80
{
    int nMode;                              // 0x00
    ClosureCopy_14058AB80 tCall;            // 0x08

    Bound_14058AB80(int n, const Closure_14058AB80& t) : nMode(n), tCall(t) {}
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417398B8[];   // 0x00000001417398B8
struct Holder_14058AB80
{
    void** pTable;                          // 0x000
    int nMode;                              // 0x008
    unsigned long long aCall[0x24];         // 0x010

    __forceinline Holder_14058AB80(Bound_14058AB80& t)
    {
        pTable = g_0000000141717548;
        nMode = t.nMode;
        ::new (aCall) Object_1405ACAC0(reinterpret_cast<Object_1405ACAC0&&>(t.tCall));
        pTable = g_00000001417398B8;
    }
};

struct LoadRequest_14058AB80
{
    Text_14058AB80 sPath;                   // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14058AB80 tOnLoaded;           // 0xC0

    __forceinline LoadRequest_14058AB80(const char* t) : sPath(t)
    {
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
    __forceinline ~LoadRequest_14058AB80() { tOnLoaded.Clear(); }
    __forceinline void OnLoaded(Bound_14058AB80& t)
    {
        tOnLoaded.Clear();
        void* const pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Holder_14058AB80), 16);
        if (pMemory != &tOnLoaded)
            tOnLoaded.aWords[0] = (unsigned long long)pMemory | 1;
        ::new (pMemory) Holder_14058AB80(t);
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
    __declspec(noalias) Loaded_1407B9E10 Load(const LoadRequest_14058AB80& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Resource_1407B9E10 LoadNow(const LoadRequest_14058AB80& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
void* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(sub_00000001407B9990()); }

unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
static inline unsigned char ToLower_14058AB80(int c)
{
    return (unsigned char)((unsigned int)(c - 'A') <= 25 ? c + 32 : c);
}
__forceinline unsigned int HashText_14058AB80(const char* szText)
{
    return *szText ? sub_00000001400DD590(szText + 1, (0x811C9DC5 ^ ToLower_14058AB80(*szText)) * 0x1000193) : 0x811C9DC5;
}
void sub_0000000140BC70F0(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140BC70F0

// Where a file name's extension starts, or its end when it has none; a leading dot is part of the name.
__forceinline const char* FindExtension_14058AB80(const char* szPath)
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

struct Item_14058AB80
{
    const char* szName;                     // 0x00
    char pad08[0xB4];
    unsigned char nKind;                    // 0xBC
};
struct Entry_14058AB80
{
    unsigned int nHash;                     // 0x00
    int nPad04;
    bool bFirst;                            // 0x08
    char pad09[7];
    char aValue[0x18];                      // 0x10
    Item_14058AB80* pItems;                 // 0x28
    unsigned long long nItems;              // 0x30
    unsigned long long n38;                 // 0x38
};
struct Span_14058AB80
{
    Entry_14058AB80* pData;
    unsigned long long nSize;
};
__forceinline Entry_14058AB80* FindIn(Span_14058AB80 t, unsigned int nHash)
{
    Entry_14058AB80* pFirst = t.pData;
    Entry_14058AB80* pEnd = &t.pData[t.nSize];
    Entry_14058AB80* pLast = &t.pData[t.nSize];
    while (pFirst != pLast)
    {
        Entry_14058AB80* pMiddle = pFirst + (pLast - pFirst) / 2;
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
struct Entries_14058AB80
{
    Entry_14058AB80* pData;                // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Entry_14058AB80* Find(unsigned int nHash) { const Span_14058AB80 t = { pData, nSize }; return FindIn(t, nHash); }
};
extern Entries_14058AB80 g_0000000141E4B1F8;   // 0x0000000141E4B1F8
// iblis: differs the same global, seen through the types this unit names

struct ObjectRef_14058AB80;
struct Children_14058AB80
{
    void* aData[3];

    void PushBack(const ObjectRef_14058AB80& tItem);   // 0x000000014059E140
};
struct Object_14058AB80
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
    Children_14058AB80 tChildren;           // 0xE40
    unsigned char nKind;                    // 0xE58
};
void sub_0000000140840C20(int nHash);   // 0x0000000140840C20
void sub_000000014083F3E0(void* pData, const void* pValue);   // 0x000000014083F3E0

struct ObjectRef_14058AB80
{
    Object_14058AB80* p;

    ObjectRef_14058AB80(const ObjectRef_14058AB80& t);
    __forceinline Object_14058AB80* Get() const { return reinterpret_cast<Object_14058AB80*>(__iso_volatile_load64(reinterpret_cast<const volatile long long*>(&p))); }
    __forceinline Object_14058AB80* operator->() const { return Get(); }
    __forceinline ~ObjectRef_14058AB80()
    {
        if (Object_14058AB80* const q = Get())
            sub_0000000140840C20(q->nHash);
    }
};
struct Acquired_14058AB80
{
    ObjectRef_14058AB80 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
Acquired_14058AB80 sub_0000000140840520(const char* pName);   // 0x0000000140840520
ObjectRef_14058AB80 sub_000000014083F070(const char* pName, int nMode);   // 0x000000014083F070

struct Settings_14085BA30
{
    char pad0[0x16098];
    unsigned char nFirstKind;               // 0x16098
    unsigned char nSecondKind;              // 0x16099
};
Settings_14085BA30* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the same function, seen through the types this unit names

struct Found_1405AC710
{
    Handle_14058AB80 tResource;             // 0x00
    bool bKnown;                            // 0x10
};
Found_1405AC710 sub_00000001405AC710(Request_14058AB80 tRequest);   // 0x00000001405AC710
Handle_14058AB80 sub_00000001405ACB50(Request_14058AB80 tRequest, int nMode, int nChannel);   // 0x00000001405ACB50

// 0x000000014058AB80
Handle_14058AB80 sub_000000014058AB80(Request_14058AB80 tRequest, int nMode, int nChannel)
{
    Handle_14058AB80 tResult;
    if (tRequest.sPath.nSize != 0)
    {
        const char* const szPath = tRequest.sPath.pData;
        char szPak[0x9B];
        sub_0000000140BC70F0(szPak, sizeof(szPak), szPath, FindExtension_14058AB80(szPath) - szPath, "pak");
        const unsigned int nHash = HashText_14058AB80(szPak);
        Entry_14058AB80* const pEntry = g_0000000141E4B1F8.Find(nHash);
        if (pEntry != g_0000000141E4B1F8.pData + g_0000000141E4B1F8.nSize)
        {
            const Acquired_14058AB80 tAcquired = sub_0000000140840520(tRequest.sPath.pData);
            Object_14058AB80* const pObject = tAcquired.tObject.p;
            if (!tAcquired.bKnown)
            {
                if (pEntry->nItems > 0)
                {
                    const unsigned char nKind = pEntry->bFirst ? sub_000000014085BA30()->nFirstKind : sub_000000014085BA30()->nSecondKind;
                    const Item_14058AB80* pFound = nullptr;
                    for (const Item_14058AB80 *p = pEntry->pItems, *pEnd = p + pEntry->nItems; p != pEnd; ++p)
                    {
                        if (p->nKind == nKind)
                            pFound = p;
                    }
                    if (pFound)
                    {
                        const ObjectRef_14058AB80 tChild = sub_000000014083F070(pFound->szName, nMode);
                        Object_14058AB80* const pChild = tChild.Get();
                        Object_14058AB80* const pParent = tAcquired.tObject.Get();
                        pChild->nKind = nKind;
                        pParent->tChildren.PushBack(tChild);
                    }
                }
                sub_000000014083F3E0(pObject->aData, pEntry->aValue);
                OwnedPair_14057DE10(&tResult, &sub_00000001405AC710(tRequest).tResource);
                LoadRequest_14058AB80 tLoad(szPak);
                const Closure_14058AB80 tStart(tRequest, tResult, nHash, nChannel);
                {
                    Bound_14058AB80 tBound(nMode, tStart);
                    tLoad.OnLoaded(tBound);
                }
                GetLoader()->LoadNow(tLoad, nMode);
            }
        }
    }
    if (!tResult.pObject)
        OwnedPair_14057DE10(&tResult, &sub_00000001405ACB50(tRequest, nMode, nChannel));
    return tResult;
}
