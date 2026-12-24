// iblis: std:c++17
// load an object's own file, read it and mark the object as loaded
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
struct Path_1408DF230
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    __forceinline Path_1408DF230(const View_1400F2880& tText) { sub_00000001400F2880((String_1400357E0*)this, &tText); }
    ~Path_1408DF230()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Resource_1408DF230;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_1408DF230
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1408DF230
{
    unsigned long long aWords[10];

    Function_1408DF230() { aWords[0] = 1; }
    ~Function_1408DF230()
    {
        Handler_1408DF230* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1408DF230*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1408DF230*>(this);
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
struct Handle_1408DF230
{
    Resource_1408DF230* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_1408DF230(const Handle_1408DF230& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_1408DF230()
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

struct Request_1408DF230;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_1408DF230 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_1408DF230& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_1408DF230 LoadNow(const Request_1408DF230& tRequest)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, 0);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_1408DF230
{
    Path_1408DF230 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1408DF230 tOnLoaded;           // 0xC0

    Request_1408DF230(const View_1400F2880& t) : sPath(t), nPriority(100) {}
};

struct Resource_1408DF230
{
    void* pVtbl;                            // 0x00
    void* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
};
struct Object_1408DF230
{
    void* pVtbl;                            // 0x00
    const char* pPath;                      // 0x08
    unsigned long long nPathLength;         // 0x10
    char aPad[0xB0];                        // 0x18
    char volatile nState;                   // 0xC8
};
void sub_00000001408DEC30(void* pData, unsigned long long nSize, Object_1408DF230* pObject);   // 0x00000001408DEC30

// 0x00000001408DF230
void sub_00000001408DF230(Object_1408DF230* pObject)
{
    const Handle_1408DF230 tResource(GetLoader()->LoadNow(Request_1408DF230(*reinterpret_cast<const View_1400F2880*>(&pObject->pPath))));
    sub_00000001408DEC30(tResource.pObject->pData, tResource.pObject->nSize, pObject);
    _InterlockedExchange8(&pObject->nState, 4);
}
