// iblis: std:c++17
// load a file and build an object from it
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

struct String_1400357E0;
struct View_1400F2880
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct Path_14086FF90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    __forceinline Path_14086FF90(const View_1400F2880& tText) { sub_00000001400F2880((String_1400357E0*)this, &tText); }
    ~Path_14086FF90()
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
struct Handler_14086FF90
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_14086FF90
{
    unsigned long long aWords[10];

    Function_14086FF90() { aWords[0] = 1; }
    ~Function_14086FF90()
    {
        Handler_14086FF90* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_14086FF90*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_14086FF90*>(this);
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
struct Handle_14086FF90
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_14086FF90(const Handle_14086FF90& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_14086FF90()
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

struct Request_14086FF90;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_14086FF90 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_14086FF90& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_14086FF90 LoadNow(const Request_14086FF90& tRequest, int nMode = 0)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_14086FF90
{
    Path_14086FF90 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_14086FF90 tOnLoaded;           // 0xC0

    Request_14086FF90(const View_1400F2880& t) : sPath(t), nPriority(100) {}
};

struct Shared_14011F490;
void sub_000000014011F490(Shared_14011F490** ppObject);   // 0x000000014011F490
struct Counted_14086FF90
{
    char aPad[0x4688];                      // 0x00
    long volatile nUses;                    // 0x4688
};
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct SharedPtr_14086FF90
{
    Counted_14086FF90* p;
    __forceinline SharedPtr_14086FF90(const SharedPtr_14086FF90& t) : p(t.p)
    {
        if (p)
            _InterlockedIncrement(&p->nUses);
    }
    __forceinline ~SharedPtr_14086FF90() { sub_000000014011F490(reinterpret_cast<Shared_14011F490**>(this)); }
};

struct Thing_14086FF90
{
    const char* pName;                      // 0x00
    char aPad[0x740];                       // 0x08
    unsigned long long nCount;              // 0x748
};
void sub_0000000140B57020(const char* pFile, int nLevel, const char* pFunction, int nLine, const char* pFormat, ...);   // 0x0000000140B57020
bool sub_000000014086D090(const Handle_14086FF90* pResource, const char* pPath, Thing_14086FF90* pThing);   // 0x000000014086D090
bool sub_000000014086F4E0(Thing_14086FF90* pThing, SharedPtr_14086FF90 pOwner, int nMode);   // 0x000000014086F4E0

// 0x000000014086FF90
bool sub_000000014086FF90(SharedPtr_14086FF90 pOwner, const View_1400F2880* pPath, Thing_14086FF90* pThing)
{
    Request_14086FF90 tRequest(*pPath);
    const Handle_14086FF90 tResource(GetLoader()->LoadNow(tRequest));
    if (!sub_000000014086D090(&tResource, pPath->pText, pThing))
        return false;
    if (pThing->nCount < 2)
    {
        sub_0000000140B57020("Biome", 4, "<>", 0, "The biome %s has %d layers. Need at least two.", pThing->pName, pThing->nCount);
        return false;
    }
    if (!sub_000000014086F4E0(pThing, pOwner, 0))
        return false;
    return true;
}
