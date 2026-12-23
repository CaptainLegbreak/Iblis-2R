#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void* memcpy(void* pTo, const void* pFrom, size_t nSize);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange, memcpy)
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141E16968;   // 0x0000000141E16968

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


struct Vector3 { float x, y, z; };
struct Property;
struct Shared_1415B5060;
extern Shared_1415B5060* g_0000000141E16A20;   // 0x0000000141E16A20
// iblis: differs only its address matters here: the property that this overload is always called with
struct Target;
// One of several kinds of value, with the kind's index behind it.
struct Value
{
    explicit Value(const Vector3& tValue) : nKind(3) { new (aStorage) Vector3(tValue); }
    Value(const Value& tOther) : nKind(tOther.nKind) { memcpy(aStorage, tOther.aStorage, sizeof(aStorage)); }

    alignas(8) char aStorage[16];   // 0x00
    int nKind;                      // 0x10
};
// A property and the value it gets.
struct PropertyValue
{
    PropertyValue(void* pProperty, const Vector3& tValue) : pProperty(pProperty), tValue(tValue) {}
    PropertyValue(const PropertyValue& tOther) : pProperty(tOther.pProperty), tValue(tOther.tValue) {}

    void* pProperty;   // 0x00
    Value tValue;      // 0x08
};
// A change to hand on later, and what it is for.
struct Change
{
    Change(const SharedRef<Target>& tTarget, const PropertyValue& tValue) : tTarget(tTarget), tValue(tValue) {}

    WeakRef<Target> tTarget;   // 0x00
    PropertyValue tValue;      // 0x10
};
// The changes waiting; the array is a single static object.
struct ChangeArray
{
    void Grow(unsigned long long nWanted);   // 0x000000014057B0B0
    __forceinline void Add(const SharedRef<Target>& tTarget, const PropertyValue& tValue)
    {
        if (nSize == (nCapacity & 0x7FFFFFFFFFFFFFFFull))
            Grow((nCapacity & 0x7FFFFFFFFFFFFFFFull) + 1);
        new (&pData[nSize]) Change(tTarget, tValue);
        ++nSize;
    }

    Change* pData;                  // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
};
extern ChangeArray g_0000000141E169A8;   // 0x0000000141E169A8
// iblis: differs the whole array is one object here; the other unit only frees its first member

struct ScopedLock
{
    explicit ScopedLock(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~ScopedLock() { ReleaseSRWLockExclusive(pLock); }
    _RTL_SRWLOCK* pLock;
};

// Queues a changed vector for the object; the queue only refers to it weakly.
// 0x00000001405807B0
void sub_00000001405807B0(SharedRef<Target> tTarget, void* pProperty, const Vector3& tValue)
{
    ScopedLock tLock(&g_0000000141E16968);
    const PropertyValue tQueued((Property*)&g_0000000141E16A20, tValue);
    const SharedRef<Target> tCopy(tTarget);
    g_0000000141E169A8.Add(tCopy, tQueued);
}
