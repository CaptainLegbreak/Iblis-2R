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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_140111C30
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A string with a 0x9A-character buffer of its own.
struct String_1402A5050
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned
    char aBuffer[0x9B];                     // 0x18

    __forceinline String_1402A5050(const String_1402A5050& tOther)
    {
        sub_0000000140111C30((String_140035890*)this, (const View_140111C30*)&tOther);
    }
    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    __forceinline ~String_1402A5050()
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

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175E340[];   // 0x000000014175E340

// What both kinds of loading work start with.
struct Job_1409541D0
{
    void* pVtbl;                            // 0x00
    String_1402A5050 sPath;                 // 0x08
    char padC0[4];
    long volatile nRefs;                    // 0xC4
    char volatile nState;                   // 0xC8
};
void sub_000000014090D6F0(Job_1409541D0* pJob);   // 0x000000014090D6F0
// iblis: differs the same function, seen through the types this unit names
void sub_000000014091C340(Job_1409541D0* pJob);   // 0x000000014091C340
// iblis: differs the same function, seen through the types this unit names

struct Owner_1409541D0
{
    Job_1409541D0* p;

    __forceinline Owner_1409541D0(const Owner_1409541D0& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    __forceinline Owner_1409541D0(Owner_1409541D0&& t) : p(t.p) { t.p = nullptr; }
    __forceinline ~Owner_1409541D0()
    {
        if (p)
            sub_000000014090D6F0(p);
    }
};
struct Texture_1409541D0
{
    Job_1409541D0* p;

    __forceinline Texture_1409541D0(const Texture_1409541D0& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    __forceinline ~Texture_1409541D0()
    {
        if (p)
            sub_000000014091C340(p);
    }
};

struct Lambda_1409541D0
{
    String_1402A5050 sPath;                 // 0x00
    Owner_1409541D0 pOwner;                 // 0xB8

    __forceinline Lambda_1409541D0(const String_1402A5050& t, const Owner_1409541D0& o) : sPath(t), pOwner(o) {}
    __forceinline Lambda_1409541D0(Lambda_1409541D0&& t) : sPath(std::move(t.sPath)), pOwner(std::move(t.pOwner)) {}
};

struct Callable_1409541D0
{
    const void* pVtbl;                      // 0x00
    Lambda_1409541D0 tLambda;               // 0x08

    __forceinline Callable_1409541D0(Lambda_1409541D0&& t) : pVtbl(g_0000000141717548), tLambda(std::move(t))
    {
        pVtbl = g_000000014175E340;
    }
};

struct Handler_1409541D0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct AllocatorVtbl_1409541D0
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};
struct __declspec(align(16)) Function_1409541D0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTag;            // 0x00
    };
    unsigned long long aInline[9];

    __forceinline Function_1409541D0() : nTag(1) {}
    __forceinline void Reset()
    {
        Handler_1409541D0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1409541D0*)(nTag & ~1ULL) : (Handler_1409541D0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_1409541D0() { Reset(); }
    __forceinline void Set(Lambda_1409541D0&& t)
    {
        Reset();
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_1409541D0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Callable_1409541D0), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_1409541D0(std::move(t));
    }
};

struct Request_1409541D0
{
    String_1402A5050 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1409541D0 tOnLoaded;           // 0xC0

    __forceinline Request_1409541D0(const String_1402A5050& t) : sPath(t), nPriority(100) {}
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

struct Handle_1409541D0
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_1409541D0(const Handle_1409541D0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1409541D0()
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
    Handle_1409541D0 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_1409541D0& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Loaded_1407B9E10 LoadLater(const Request_1409541D0& tRequest) { return Load(tRequest, 1); }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990

// Starts loading an object's file unless that was done before; the owner is kept alive until the callback has run.
// 0x00000001409541D0
void sub_00000001409541D0(Texture_1409541D0 pTexture, Owner_1409541D0 pOwner)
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
    Request_1409541D0 tRequest(pTexture.p->sPath);
    tRequest.tOnLoaded.Set(Lambda_1409541D0(pTexture.p->sPath, pOwner));
    const Loaded_1407B9E10 tLoaded = static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990()))->LoadLater(tRequest);
    Handle_1409541D0 tResource(tLoaded.tResource);
}
