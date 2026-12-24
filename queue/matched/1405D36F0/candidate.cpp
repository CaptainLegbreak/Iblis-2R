// iblis: std:c++17
// Starts loading the file the object is named after: a request with the path, a priority and a callback that knows the
// path, handed to the loader at once.
#include <new>
#include <utility>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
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
extern void* g_000000014164FB28[];   // 0x000000014164FB28

struct Lambda_1405D36F0
{
    String_14025D300 sPath;

    __forceinline Lambda_1405D36F0(const String_14025D300& t) : sPath(t) {}
    __forceinline Lambda_1405D36F0(Lambda_1405D36F0&& t) : sPath(std::move(t.sPath)) {}
};

struct Callable_1405D36F0
{
    const void* pVtbl;                      // 0x00
    Lambda_1405D36F0 tLambda;               // 0x08

    __forceinline Callable_1405D36F0(Lambda_1405D36F0&& t) : pVtbl(g_000000014162B7F8), tLambda(std::move(t))
    {
        pVtbl = (const char*)g_000000014164FB28;
    }
};

struct Handler_1405D36F0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct __declspec(align(16)) Function_1405D36F0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTag;            // 0x00
    };
    unsigned long long aInline[9];

    __forceinline Function_1405D36F0() : nTag(1) {}
    __forceinline void Reset()
    {
        Handler_1405D36F0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1405D36F0*)(nTag & ~1ULL) : (Handler_1405D36F0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_1405D36F0() { Reset(); }
    __forceinline void Set(Lambda_1405D36F0&& t)
    {
        Reset();
        void* pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Callable_1405D36F0), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_1405D36F0(std::move(t));
    }
};

struct Request_1405D36F0
{
    String_14025D300 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1405D36F0 tOnLoaded;           // 0xC0

    __forceinline Request_1405D36F0(const String_14025D300& t) : sPath(t) { nPriority = 0xFF; }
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

struct Handle_1405D36F0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1405D36F0(const Handle_1405D36F0& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1405D36F0()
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
    Handle_1405D36F0 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_1405D36F0& tRequest, int nMode);   // 0x000000014074A160
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0

struct Resource_1405D36F0
{
    void* pVtbl;                            // 0x00
    String_14025D300 sPath;                 // 0x08
    char padC0[8];
    char volatile nState;                   // 0xC8
};

// 0x00000001405D36F0
void sub_00000001405D36F0(Resource_1405D36F0* pThis)
{
    Request_1405D36F0 tRequest(pThis->sPath);
    tRequest.tOnLoaded.Set(Lambda_1405D36F0(pThis->sPath));
    _InterlockedExchange8(&pThis->nState, 2);
    const Loaded_14074A160 tLoaded = static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0()))->Load(tRequest, 1);
    Handle_1405D36F0 tResource(tLoaded.tResource);
}
