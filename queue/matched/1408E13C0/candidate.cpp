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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_140111C30
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct Path_1408E13C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    __forceinline Path_1408E13C0(const View_140111C30& tText) { sub_0000000140111C30((String_140035890*)this, &tText); }
    ~Path_1408E13C0()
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
struct Handler_1408E13C0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1408E13C0
{
    unsigned long long aWords[10];

    Function_1408E13C0() { aWords[0] = 1; }
    ~Function_1408E13C0()
    {
        Handler_1408E13C0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1408E13C0*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1408E13C0*>(this);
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
struct Handle_1408E13C0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_1408E13C0(const Handle_1408E13C0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1408E13C0()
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

struct Request_1408E13C0;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_1408E13C0 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_1408E13C0& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_1408E13C0 LoadNow(const Request_1408E13C0& tRequest, int nMode = 0)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, nMode);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_1408E13C0
{
    Path_1408E13C0 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1408E13C0 tOnLoaded;           // 0xC0

    Request_1408E13C0(const View_140111C30& t) : sPath(t), nPriority(100) {}
};

struct Shared_140144890;
void sub_0000000140144890(Shared_140144890** ppObject);   // 0x0000000140144890
struct Counted_1408E13C0
{
    char aPad[0x4688];                      // 0x00
    long volatile nUses;                    // 0x4688
};
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct SharedPtr_1408E13C0
{
    Counted_1408E13C0* p;
    __forceinline SharedPtr_1408E13C0(const SharedPtr_1408E13C0& t) : p(t.p)
    {
        if (p)
            _InterlockedIncrement(&p->nUses);
    }
    __forceinline ~SharedPtr_1408E13C0() { sub_0000000140144890(reinterpret_cast<Shared_140144890**>(this)); }
};

struct Thing_1408E13C0
{
    const char* pName;                      // 0x00
    char aPad[0x740];                       // 0x08
    unsigned long long nCount;              // 0x748
};
void sub_0000000140BD1C10(const char* pFile, int nLevel, const char* pFunction, int nLine, const char* pFormat, ...);   // 0x0000000140BD1C10
bool sub_00000001408DE520(const Handle_1408E13C0* pResource, const char* pPath, Thing_1408E13C0* pThing);   // 0x00000001408DE520
bool sub_00000001408E0920(Thing_1408E13C0* pThing, SharedPtr_1408E13C0 pOwner, int nMode);   // 0x00000001408E0920

// 0x00000001408E13C0
bool sub_00000001408E13C0(SharedPtr_1408E13C0 pOwner, const View_140111C30* pPath, Thing_1408E13C0* pThing)
{
    Request_1408E13C0 tRequest(*pPath);
    const Handle_1408E13C0 tResource(GetLoader()->LoadNow(tRequest));
    if (!sub_00000001408DE520(&tResource, pPath->pText, pThing))
        return false;
    if (pThing->nCount < 2)
    {
        sub_0000000140BD1C10("Biome", 4, "<>", 0, "The biome %s has %d layers. Need at least two.", pThing->pName, pThing->nCount);
        return false;
    }
    if (!sub_00000001408E0920(pThing, pOwner, 0))
        return false;
    return true;
}
