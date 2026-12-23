#include "D2R/Allocator.h"

#include <xmmintrin.h>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange, _InterlockedIncrement)

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141E293C8;   // 0x0000000141E293C8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The reference counts of a shared object.
class __declspec(novtable) RefCount
{
public:
    RefCount() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef
{
    T* pObject;            // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount* c) : pObject(p), pRefCount(c) {}
    SharedRef(const SharedRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef t(static_cast<SharedRef&&>(o));
        Swap(t);
        return *this;
    }
};
template <class T> struct WeakRef
{
    T* pObject;            // 0x00
    RefCount* pRefCount;   // 0x08

    WeakRef() : pObject(nullptr), pRefCount(nullptr) {}
    WeakRef(T* p, RefCount* c) : pObject(p), pRefCount(c)
    {
        if (pRefCount)
            pRefCount->AddWeak();
    }
    explicit WeakRef(const SharedRef<T>& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount)
            pRefCount->AddWeak();
    }
    ~WeakRef()
    {
        if (pRefCount)
            pRefCount->ReleaseWeak();
    }
    WeakRef& operator=(const SharedRef<T>& o)
    {
        WeakRef(o).Swap(*this);
        return *this;
    }
    void Swap(WeakRef& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
};

// The path of a resource.
struct Path
{
    explicit Path(const char* pText);   // 0x0000000140069D50
    ~Path()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0xA8];             // 0x18
};

struct ResourceBase
{
    explicit ResourceBase(const char* pPath);   // 0x00000001406DC600
    virtual void* DeletingDestructor(unsigned int nFlags);

    char _pad08[0x128 - 0x08];
    bool b128;          // 0x128
    bool bRequested;    // 0x129
    char _pad12A[0x158 - 0x12A];
};
template <class T> struct EnableShared
{
    WeakRef<T> tSelf;   // 0x158
};
// A vector with room for its first elements in place; the capacity's top bit marks that room.
template <class T, int N> struct InlineVector
{
    T* pData;                       // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    alignas(8) char aBuffer[N * sizeof(T)];    // 0x18

    InlineVector() : pData((T*)aBuffer), nSize(0), nCapacity(0x8000000000000000ull | N) {}
};
// blz::string with room for a path.
struct Name
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    Name() : pData(aBuffer), nSize(0)
    {
        pData[0] = 0;
        nCapacity = 0x800000000000009Aull;
    }
};
template <int N> struct Record
{
    alignas(8) char aData[N];
};
template <class T> struct Vector
{
    T* pData = nullptr;
    unsigned long long nSize = 0;
    unsigned long long nCapacity = 0;
};
struct Bounds
{
    float aMinimum[4];
    float aMaximum[4];

    Bounds()
    {
        _mm_storeu_ps(aMinimum, _mm_setr_ps(3.4028234663852886e+38f, 3.4028234663852886e+38f, 3.4028234663852886e+38f, 1.0f));
        _mm_storeu_ps(aMaximum, _mm_setr_ps(-3.4028234663852886e+38f, -3.4028234663852886e+38f, -3.4028234663852886e+38f, 1.0f));
    }
};
struct Resource : ResourceBase, EnableShared<Resource>   // vtable 0x0000000141748368
{
    __forceinline explicit Resource(const char* pPath) : ResourceBase(pPath) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140702070

    Name tName;                               // 0x168
    InlineVector<Record<0xC0>, 16> tFirst;    // 0x220
    InlineVector<Record<0xB8>, 4> tSecond;    // 0xE38
    Vector<int> tThird;                       // 0x1130
    char unk0x1148[8];
    Bounds tBounds;                           // 0x1150
};
// The counts with the resource in place.
struct ResourceBlock : RefCount   // vtable 0x00000001417320F0
{
    __forceinline explicit ResourceBlock(const char* pPath) : tResource(pPath) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    int GetDeleter() override;    // 0x0000000140087430
    void Destroy() override;      // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400

    Resource tResource;   // 0x10
};

SharedRef<Resource> sub_0000000140535730(const char* pPath);   // 0x0000000140535730
// The loaded resources by path; the map is a single static object.
struct ResourceMap;
WeakRef<Resource>& sub_00000001405BAE20(ResourceMap* pMap, const Path& tPath);   // 0x00000001405BAE20
extern ResourceMap g_0000000141BBFD00;   // 0x0000000141BBFD00

struct LoadRequest
{
    ~LoadRequest();   // 0x0000000140066270

    const char* pPath;       // 0x00
    char _pad08[0xE0];
};
struct LoadResult
{
    LoadResult(const SharedRef<Resource>& t, bool b) : tResource(t), bLoaded(b) {}

    SharedRef<Resource> tResource;   // 0x00
    bool bLoaded;                    // 0x10, it was there already
};
struct ScopedLock
{
    explicit ScopedLock(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~ScopedLock() { LeaveCriticalSection(pLock); }
    CRITICAL_SECTION* pLock;
};

__forceinline SharedRef<Resource> MakeResource(const char* pPath)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(ResourceBlock), 16);
    ResourceBlock* const pBlock = !pMemory ? nullptr : new (pMemory) ResourceBlock(pPath);
    Resource* const pResource = &pBlock->tResource;
    EnableShared<Resource>* const pShared = pResource;
    if (pShared)
        WeakRef<Resource>(pResource, pBlock).Swap(pShared->tSelf);
    return SharedRef<Resource>(pResource, pBlock);
}

// Gives the resource for a request, making it and entering it in the map when it is not loaded yet.
// 0x00000001405F7240
LoadResult sub_00000001405F7240(LoadRequest tRequest)
{
    SharedRef<Resource> tResource;
    ScopedLock tLock(&g_0000000141E293C8);
    tResource = sub_0000000140535730(tRequest.pPath);
    const bool bLoaded = tResource.pObject != nullptr;
    if (!tResource.pObject)
    {
        tResource = MakeResource(tRequest.pPath);
        {
            const Path tPath(tRequest.pPath);
            sub_00000001405BAE20(&g_0000000141BBFD00, tPath) = tResource;
        }
        tResource.pObject->bRequested = true;
    }
    return LoadResult(tResource, bLoaded);
}
