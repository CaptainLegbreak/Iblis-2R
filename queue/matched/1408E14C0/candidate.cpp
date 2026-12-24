#include <new>
#include <utility>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" char _InterlockedCompareExchange8(char volatile* pTarget, char nValue, char nComparand);
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier, _InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedExchange8)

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

// A string with a 0x9A-character buffer of its own.
struct String_14025D300
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned
    char aBuffer[0x9B];                     // 0x18

    __forceinline String_14025D300(const String_14025D300& tOther)
    {
        sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&tOther);
    }
    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    __forceinline ~String_14025D300()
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

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141671158[];   // 0x0000000141671158

// What both kinds of loading work start with.
struct Job_1408E14C0
{
    void* pVtbl;                            // 0x00
    String_14025D300 sPath;                 // 0x08
    char padC0[4];
    long volatile nRefs;                    // 0xC4
    char volatile nState;                   // 0xC8
};
void sub_000000014089C0D0(Job_1408E14C0* pJob);   // 0x000000014089C0D0
// iblis: differs the same function, seen through the types this unit names
void sub_00000001408AAD30(Job_1408E14C0* pJob);   // 0x00000001408AAD30
// iblis: differs the same function, seen through the types this unit names

struct Owner_1408E14C0
{
    Job_1408E14C0* p;

    __forceinline Owner_1408E14C0(const Owner_1408E14C0& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    __forceinline Owner_1408E14C0(Owner_1408E14C0&& t) : p(t.p) { t.p = nullptr; }
    __forceinline ~Owner_1408E14C0()
    {
        if (p)
            sub_000000014089C0D0(p);
    }
};
struct Texture_1408E14C0
{
    Job_1408E14C0* p;

    __forceinline Texture_1408E14C0(const Texture_1408E14C0& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    __forceinline ~Texture_1408E14C0()
    {
        if (p)
            sub_00000001408AAD30(p);
    }
};

struct Lambda_1408E14C0
{
    String_14025D300 sPath;                 // 0x00
    Owner_1408E14C0 pOwner;                 // 0xB8

    __forceinline Lambda_1408E14C0(const String_14025D300& t, const Owner_1408E14C0& o) : sPath(t), pOwner(o) {}
    __forceinline Lambda_1408E14C0(Lambda_1408E14C0&& t) : sPath(std::move(t.sPath)), pOwner(std::move(t.pOwner)) {}
};

struct Callable_1408E14C0
{
    const void* pVtbl;                      // 0x00
    Lambda_1408E14C0 tLambda;               // 0x08

    __forceinline Callable_1408E14C0(Lambda_1408E14C0&& t) : pVtbl(g_000000014162B7F8), tLambda(std::move(t))
    {
        pVtbl = g_0000000141671158;
    }
};

struct Handler_1408E14C0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct AllocatorVtbl_1408E14C0
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct __declspec(align(16)) Function_1408E14C0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTag;            // 0x00
    };
    unsigned long long aInline[9];

    __forceinline Function_1408E14C0() : nTag(1) {}
    __forceinline void Reset()
    {
        Handler_1408E14C0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1408E14C0*)(nTag & ~1ULL) : (Handler_1408E14C0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_1408E14C0() { Reset(); }
    __forceinline void Set(Lambda_1408E14C0&& t)
    {
        Reset();
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_1408E14C0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Callable_1408E14C0), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_1408E14C0(std::move(t));
    }
};

struct Request_1408E14C0
{
    String_14025D300 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1408E14C0 tOnLoaded;           // 0xC0

    __forceinline Request_1408E14C0(const String_14025D300& t) : sPath(t), nPriority(100) {}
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

struct Handle_1408E14C0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1408E14C0(const Handle_1408E14C0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1408E14C0()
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
    Handle_1408E14C0 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_1408E14C0& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Loaded_14074A160 LoadLater(const Request_1408E14C0& tRequest) { return Load(tRequest, 1); }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0

// Starts loading an object's file unless that was done before; the owner is kept alive until the callback has run.
// 0x00000001408E14C0
void sub_00000001408E14C0(Texture_1408E14C0 pTexture, Owner_1408E14C0 pOwner)
{
    char nState = 0;
    do
    {
        const char nOld = _InterlockedCompareExchange8(&pTexture.p->nState, 2, nState);
        if (nOld == nState)
            break;
        nState = nOld;
    } while ((unsigned char)nState < 2);
    if (pTexture.p->nState == 4)
        return;
    Request_1408E14C0 tRequest(pTexture.p->sPath);
    tRequest.tOnLoaded.Set(Lambda_1408E14C0(pTexture.p->sPath, pOwner));
    const Loaded_14074A160 tLoaded = static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0()))->LoadLater(tRequest);
    Handle_1408E14C0 tResource(tLoaded.tResource);
}
