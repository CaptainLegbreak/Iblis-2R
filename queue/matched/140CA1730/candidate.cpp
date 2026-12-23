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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Resource_140CA1730;

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_140CA1730
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140CA1730
{
    unsigned long long aWords[10];

    Function_140CA1730() { aWords[0] = 1; }
    ~Function_140CA1730()
    {
        Handler_140CA1730* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_140CA1730*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_140CA1730*>(this);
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
struct Handle_140CA1730
{
    Resource_140CA1730* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Handle_140CA1730(const Handle_140CA1730& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~Handle_140CA1730()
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

struct Request_140CA1730;

// What a load returns: the resource and a flag.
struct Loaded_1407B9E10
{
    Handle_140CA1730 tResource;             // 0x00
    bool bFlag;                             // 0x10
};

struct Loader_1407B9990
{
    // noalias (non-original): link-time code generation knew that Load keeps no pointer to its result.
    __declspec(noalias) Loaded_1407B9E10 Load(const Request_140CA1730& tRequest, int nMode);   // 0x00000001407B9E10
    __forceinline Handle_140CA1730 LoadNow(const Request_140CA1730& tRequest)
    {
        const Loaded_1407B9E10 tLoaded = Load(tRequest, 0);
        return tLoaded.tResource;
    }
};
struct Registry_1407B9990;
Registry_1407B9990* sub_00000001407B9990();   // 0x00000001407B9990
__forceinline Loader_1407B9990* GetLoader() { return static_cast<Loader_1407B9990*>(((void*)sub_00000001407B9990())); }

// A request to load one file: its path, a priority and what to call once it is loaded.
struct Request_140CA1730
{
    String_140069D50 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140CA1730 tOnLoaded;           // 0xC0

    Request_140CA1730(const char* t) : sPath(t), nPriority(100) {}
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

unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

struct Resource_140CA1730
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
typedef unsigned char Palette_140CA1730[0x1500];
extern Palette_140CA1730 g_0000000141F58F00[];   // 0x0000000141F58F00

// 0x0000000140CA1730
void sub_0000000140CA1730(const char* pName, int nIndex)
{
    char aPath[0x100];
    CopyText(aPath, "data/global/items/Palette/", sizeof(aPath));
    sub_0000000140BC5F20(aPath, sizeof(aPath), pName);
    sub_0000000140BC5F20(aPath, sizeof(aPath), ".dat");
    const Handle_140CA1730 tResource(GetLoader()->LoadNow(Request_140CA1730(aPath)));
    if (tResource.pObject->GetState() != 3)
        memset(g_0000000141F58F00[nIndex], 0, 0x1500);
    else
        memcpy(g_0000000141F58F00[nIndex], tResource.pObject->pData, 0x1500);
}
