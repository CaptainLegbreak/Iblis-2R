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
extern void* g_000000014173C760[];   // 0x000000014173C760

struct Lambda_140643060
{
    String_1402A5050 sPath;

    __forceinline Lambda_140643060(const String_1402A5050& t) : sPath(t) {}
    __forceinline Lambda_140643060(Lambda_140643060&& t) : sPath(std::move(t.sPath)) {}
};

struct Callable_140643060
{
    const void* pVtbl;                      // 0x00
    Lambda_140643060 tLambda;               // 0x08

    __forceinline Callable_140643060(Lambda_140643060&& t) : pVtbl(g_0000000141717548), tLambda(std::move(t))
    {
        pVtbl = (const char*)g_000000014173C760;
    }
};

struct Handler_140643060
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap.
struct __declspec(align(16)) Function_140643060
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTag;            // 0x00
    };
    unsigned long long aInline[9];

    __forceinline Function_140643060() : nTag(1) {}
    __forceinline void Reset()
    {
        Handler_140643060* p = (*(const unsigned char*)&nTag & 1) ? (Handler_140643060*)(nTag & ~1ULL) : (Handler_140643060*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_140643060() { Reset(); }
    __forceinline void Set(Lambda_140643060&& t)
    {
        Reset();
        void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Callable_140643060), 16);
        if (pMemory != this)
            nTag = (unsigned long long)pMemory | 1;
        new (pMemory) Callable_140643060(std::move(t));
    }
};

struct Request_140643060
{
    String_1402A5050 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140643060 tOnLoaded;           // 0xC0

    __forceinline Request_140643060(const String_1402A5050& t) : sPath(t) { nPriority = 0xFF; }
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

struct Handle_140643060
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140643060(const Handle_140643060& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140643060()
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
    Handle_140643060 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_140643060& tRequest, int nMode);   // 0x00000001407B9E10
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990

struct Resource_140643060
{
    void* pVtbl;                            // 0x00
    String_1402A5050 sPath;                 // 0x08
    char padC0[8];
    char volatile nState;                   // 0xC8
};

// 0x0000000140643060
void sub_0000000140643060(Resource_140643060* pThis)
{
    Request_140643060 tRequest(pThis->sPath);
    tRequest.tOnLoaded.Set(Lambda_140643060(pThis->sPath));
    _InterlockedExchange8(&pThis->nState, 2);
    const Loaded_1407B9E10 tLoaded = static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990()))->Load(tRequest, 1);
    Handle_140643060 tResource(tLoaded.tResource);
}
