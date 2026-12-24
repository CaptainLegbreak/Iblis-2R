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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_14051C170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18
};
String_14051C170* sub_00000001400F2880(String_14051C170* pString, const String_14051C170* pOther);   // 0x00000001400F2880
// iblis: differs the same function, seen through the types this unit names
struct Text_14051C170 : String_14051C170
{
    Text_14051C170(const char* pText);     // 0x0000000140064800
    ~Text_14051C170()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_14051C170
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14051C170
{
    unsigned long long aWords[9];

    void Clear()
    {
        Handler_14051C170* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14051C170*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14051C170*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
Function_14051C170* sub_000000014050DEF0(Function_14051C170* pThis, const Function_14051C170* pOther);   // 0x000000014050DEF0
// iblis: differs the same function, seen through the types this unit names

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
struct Handle_14051C170
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_14051C170() : pObject(nullptr), pRefCount(nullptr) {}
    Handle_14051C170(const Handle_14051C170& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
        __forceinline ~Handle_14051C170()
    {
        RefCount_00000001407D5F40* const pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

Handle_14051C170* OwnedPair_14050F400(Handle_14051C170* pTo, Handle_14051C170* pFrom);   // 0x00000001400869B0
// iblis: differs the same function, seen through the types this unit names

struct LoadRequest;
void sub_0000000140061370(LoadRequest* pThis);   // 0x0000000140061370
// iblis: differs the same function, seen through the types this unit names

// A request to load one file: its path, a priority and what to call once it is loaded.
struct LoadRequest
{
    String_14051C170 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14051C170 tOnLoaded;           // 0xC0

    __forceinline LoadRequest(const LoadRequest& t)
    {
        sub_00000001400F2880(&sPath, &t.sPath);
        nPriority = t.nPriority;
        sub_000000014050DEF0(&tOnLoaded, &t.tOnLoaded);
    }
    __forceinline ~LoadRequest() { sub_0000000140061370(this); }
};

// What runs once the bank's file is loaded: load the stream itself.
struct Closure_14051C170
{
    LoadRequest tRequest;             // 0x000
    Handle_14051C170 tResult;               // 0x108
    unsigned int nHash;                     // 0x118
    int nChannel;                           // 0x11C

    __forceinline Closure_14051C170(const LoadRequest& t, const Handle_14051C170& r, unsigned int h, int n) : tRequest(t), tResult(r), nHash(h), nChannel(n) {}
};
struct ClosureCopy_14051C170
{
    unsigned long long aData[0x24];

    ClosureCopy_14051C170(const Closure_14051C170& t);                                    // 0x000000014051CCB0
    __forceinline ~ClosureCopy_14051C170()
    {
        reinterpret_cast<Handle_14051C170*>(&aData[0x21])->~Handle_14051C170();
        sub_0000000140061370(reinterpret_cast<LoadRequest*>(this));
    }
};
struct Object_14053E190
{
    unsigned long long aData[0x24];

    Object_14053E190(Object_14053E190&& other);   // 0x000000014053E190
};
struct Bound_14051C170
{
    int nMode;                              // 0x00
    ClosureCopy_14051C170 tCall;            // 0x08

    Bound_14051C170(int n, const Closure_14051C170& t) : nMode(n), tCall(t) {}
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164CD10[];   // 0x000000014164CD10
struct Holder_14051C170
{
    void** pTable;                          // 0x000
    int nMode;                              // 0x008
    unsigned long long aCall[0x24];         // 0x010

    __forceinline Holder_14051C170(Bound_14051C170& t)
    {
        pTable = g_000000014162B7F8;
        nMode = t.nMode;
        ::new (aCall) Object_14053E190(reinterpret_cast<Object_14053E190&&>(t.tCall));
        pTable = g_000000014164CD10;
    }
};

struct LoadRequest_14051C170
{
    Text_14051C170 sPath;                   // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14051C170 tOnLoaded;           // 0xC0

    __forceinline LoadRequest_14051C170(const char* t) : sPath(t)
    {
        nPriority = 100;
        tOnLoaded.aWords[0] = 1;
    }
    __forceinline ~LoadRequest_14051C170() { tOnLoaded.Clear(); }
    __forceinline void OnLoaded(Bound_14051C170& t)
    {
        tOnLoaded.Clear();
        void* const pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Holder_14051C170), 16);
        if (pMemory != &tOnLoaded)
            tOnLoaded.aWords[0] = (unsigned long long)pMemory | 1;
        ::new (pMemory) Holder_14051C170(t);
    }
};

// The same reference as the loader hands it out.
struct Resource_14074A160
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Resource_14074A160(const Resource_14074A160& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Resource_14074A160()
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

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Resource_14074A160 tResource;           // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const LoadRequest_14051C170& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Resource_14074A160 LoadNow(const LoadRequest_14051C170& tRequest, int nMode = 0)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }

unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
static inline unsigned char ToLower_14051C170(int c)
{
    return (unsigned char)((unsigned int)(c - 'A') <= 25 ? c + 32 : c);
}
__forceinline unsigned int HashText_14051C170(const char* szText)
{
    return *szText ? sub_00000001400C5D90(szText + 1, (0x811C9DC5 ^ ToLower_14051C170(*szText)) * 0x1000193) : 0x811C9DC5;
}
void sub_0000000140B4CC80(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140B4CC80

// Where a file name's extension starts, or its end when it has none; a leading dot is part of the name.
__forceinline const char* FindExtension_14051C170(const char* szPath)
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

struct Item_14051C170
{
    const char* szName;                     // 0x00
    char pad08[0xB4];
    unsigned char nKind;                    // 0xBC
};
struct Entry_14051C170
{
    unsigned int nHash;                     // 0x00
    int nPad04;
    bool bFirst;                            // 0x08
    char pad09[7];
    char aValue[0x18];                      // 0x10
    Item_14051C170* pItems;                 // 0x28
    unsigned long long nItems;              // 0x30
    unsigned long long n38;                 // 0x38
};
struct Span_14051C170
{
    Entry_14051C170* pData;
    unsigned long long nSize;
};
__forceinline Entry_14051C170* FindIn(Span_14051C170 t, unsigned int nHash)
{
    Entry_14051C170* pFirst = t.pData;
    Entry_14051C170* pEnd = &t.pData[t.nSize];
    Entry_14051C170* pLast = &t.pData[t.nSize];
    while (pFirst != pLast)
    {
        Entry_14051C170* pMiddle = pFirst + (pLast - pFirst) / 2;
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
    Entry_14051C170* pData;                // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Entry_14051C170* Find(unsigned int nHash) { const Span_14051C170 t = { pData, nSize }; return FindIn(t, nHash); }
};
extern Array_14152C3D0 g_0000000141D5BF48;   // 0x0000000141D5BF48

struct ObjectRef_1407CDF10;
struct Children_14051C170
{
    void* aData[3];

    void PushBack(const ObjectRef_1407CDF10& tItem);   // 0x000000014052F810
};
struct Object_14051C170
{
    unsigned int nHash;                     // 0x000
    int nPad04;
    char aData[0xE30];                      // 0x008
    long volatile nUsers;                   // 0xE38
    Children_14051C170 tChildren;           // 0xE40
    unsigned char nKind;                    // 0xE58
};
void sub_00000001407CFAC0(int nHash);   // 0x00000001407CFAC0
void sub_00000001407CE280(void* pData, const void* pValue);   // 0x00000001407CE280

struct ObjectRef_1407CDF10
{
    Object_14051C170* p;

    ObjectRef_1407CDF10(const ObjectRef_1407CDF10& t);
    __forceinline Object_14051C170* Get() const { return reinterpret_cast<Object_14051C170*>(__iso_volatile_load64(reinterpret_cast<const volatile long long*>(&p))); }
    __forceinline Object_14051C170* operator->() const { return Get(); }
    __forceinline ~ObjectRef_1407CDF10()
    {
        if (Object_14051C170* const q = Get())
            sub_00000001407CFAC0(q->nHash);
    }
};
struct Acquired_1407CDF10
{
    ObjectRef_1407CDF10 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
Acquired_1407CDF10 sub_00000001407CF3C0(const char* pName);   // 0x00000001407CF3C0
ObjectRef_1407CDF10 sub_00000001407CDF10(const char* pName, int nMode);   // 0x00000001407CDF10

struct Settings_1407EA880
{
    char pad0[0x16098];
    unsigned char nFirstKind;               // 0x16098
    unsigned char nSecondKind;              // 0x16099
};
Settings_1407EA880* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the same function, seen through the types this unit names

struct LoadResult
{
    Handle_14051C170 tResource;             // 0x00
    bool bKnown;                            // 0x10
};
LoadResult sub_000000014053DDE0(LoadRequest tRequest);   // 0x000000014053DDE0
Handle_14051C170 sub_000000014053E220(LoadRequest tRequest, int nMode, int nChannel);   // 0x000000014053E220

// 0x000000014051C170
Handle_14051C170 sub_000000014051C170(LoadRequest tRequest, int nMode, int nChannel)
{
    Handle_14051C170 tResult;
    if (tRequest.sPath.nSize != 0)
    {
        const char* const szPath = tRequest.sPath.pData;
        char szPak[0x9B];
        sub_0000000140B4CC80(szPak, sizeof(szPak), szPath, FindExtension_14051C170(szPath) - szPath, "pak");
        const unsigned int nHash = HashText_14051C170(szPak);
        Entry_14051C170* const pEntry = g_0000000141D5BF48.Find(nHash);
        if (pEntry != g_0000000141D5BF48.pData + g_0000000141D5BF48.nSize)
        {
            const Acquired_1407CDF10 tAcquired = sub_00000001407CF3C0(tRequest.sPath.pData);
            Object_14051C170* const pObject = tAcquired.tObject.p;
            if (!tAcquired.bKnown)
            {
                if (pEntry->nItems > 0)
                {
                    const unsigned char nKind = pEntry->bFirst ? sub_00000001407EA880()->nFirstKind : sub_00000001407EA880()->nSecondKind;
                    const Item_14051C170* pFound = nullptr;
                    for (const Item_14051C170 *p = pEntry->pItems, *pEnd = p + pEntry->nItems; p != pEnd; ++p)
                    {
                        if (p->nKind == nKind)
                            pFound = p;
                    }
                    if (pFound)
                    {
                        const ObjectRef_1407CDF10 tChild = sub_00000001407CDF10(pFound->szName, nMode);
                        Object_14051C170* const pChild = tChild.Get();
                        Object_14051C170* const pParent = tAcquired.tObject.Get();
                        pChild->nKind = nKind;
                        pParent->tChildren.PushBack(tChild);
                    }
                }
                sub_00000001407CE280(pObject->aData, pEntry->aValue);
                OwnedPair_14050F400(&tResult, &sub_000000014053DDE0(tRequest).tResource);
                LoadRequest_14051C170 tLoad(szPak);
                const Closure_14051C170 tStart(tRequest, tResult, nHash, nChannel);
                {
                    Bound_14051C170 tBound(nMode, tStart);
                    tLoad.OnLoaded(tBound);
                }
                GetLoader()->LoadNow(tLoad, nMode);
            }
        }
    }
    if (!tResult.pObject)
        OwnedPair_14050F400(&tResult, &sub_000000014053E220(tRequest, nMode, nChannel));
    return tResult;
}
