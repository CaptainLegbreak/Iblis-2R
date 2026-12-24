// iblis: std:c++17
// load an item palette by name into its slot of the palette table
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

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Resource_140C25C20;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_140C25C20
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140C25C20
{
    unsigned long long aWords[10];

    Function_140C25C20() { aWords[0] = 1; }
    ~Function_140C25C20()
    {
        Handler_140C25C20* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140C25C20*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140C25C20*>(this);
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
struct Handle_140C25C20
{
    Resource_140C25C20* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Handle_140C25C20(const Handle_140C25C20& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140C25C20()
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

struct Request_140C25C20;

// What a load returns: the resource and a flag.
struct Loaded_14074A160
{
    Handle_140C25C20 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_140749CE0
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_14074A160 Load(const Request_140C25C20& tRequest, int nMode);   // 0x000000014074A160
    __forceinline Handle_140C25C20 LoadNow(const Request_140C25C20& tRequest)
    {
        const Loaded_14074A160 tLoaded = Load(tRequest, 0);
        return tLoaded.tResource;
    }
};
struct Registry_140749CE0;
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
__forceinline Loader_140749CE0* GetLoader() { return static_cast<Loader_140749CE0*>(((void*)sub_0000000140749CE0())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_140C25C20
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140C25C20 tOnLoaded;           // 0xC0

    Request_140C25C20(const char* t) : sPath(t), nPriority(100) {}
};

extern "C" unsigned long long strlen(const char* pText);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nBytes);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nBytes);

__forceinline void CopyText(char* pDest, const char* pText, unsigned long long nSize)
{
    const unsigned long long nText = strlen(pText);
    const unsigned long long nLength = nText < nSize - 1 ? nText : nSize - 1;
    memcpy(pDest, pText, nLength);
    pDest[nLength] = 0;
}

unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

struct Resource_140C25C20
{
    int nState;                             // 0x00
    void* pData;                            // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline int GetState() const
    {
        const int n = nState;
        _ReadWriteBarrier();                // an atomic load
        return n;
    }
};
typedef unsigned char Palette_140C25C20[0x1500];
extern Palette_140C25C20 g_0000000141E69C90[];   // 0x0000000141E69C90

// 0x0000000140C25C20
void sub_0000000140C25C20(const char* pName, int nIndex)
{
    char aPath[0x100];
    CopyText(aPath, "data/global/items/Palette/", sizeof(aPath));
    sub_0000000140B4BB80(aPath, sizeof(aPath), pName);
    sub_0000000140B4BB80(aPath, sizeof(aPath), ".dat");
    const Handle_140C25C20 tResource(GetLoader()->LoadNow(Request_140C25C20(aPath)));
    if (tResource.pObject->GetState() != 3)
        memset(g_0000000141E69C90[nIndex], 0, 0x1500);
    else
        memcpy(g_0000000141E69C90[nIndex], tResource.pObject->pData, 0x1500);
}
