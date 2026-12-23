// The move constructor of a callable: what it captured is moved over, except for the weakly held object.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// The counts of a shared object.
struct RefCount_1405F7E90
{
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    bool IncrefNz()
    {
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

// A shared reference; a copy of one whose object is gone is empty.
struct SharedRef_1405F7E90
{
    void* pObject;               // 0x00
    RefCount_1405F7E90* pRefCount;   // 0x08

    SharedRef_1405F7E90(const SharedRef_1405F7E90& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef_1405F7E90(SharedRef_1405F7E90&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
};

// A pointer that is moved, not copied.
struct Owned_1405F7E90
{
    void* p;

    Owned_1405F7E90(Owned_1405F7E90&& t) : p(t.p) { t.p = nullptr; }
};

struct Captures_1405F7E90
{
    SharedRef_1405F7E90 tFirst;     // 0x00
    SharedRef_1405F7E90 tSecond;    // 0x10

    Captures_1405F7E90(Captures_1405F7E90&& t)
        : tFirst(static_cast<SharedRef_1405F7E90&&>(t.tFirst)), tSecond(t.tSecond)
    {
    }
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects.
struct CallableBase_1405F7E90   // vtable 0x0000000141717B20
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual bool Invoke() = 0;
    virtual void MoveTo(void* pWhere) = 0;
};

struct Callable_1405F7E90 : CallableBase_1405F7E90, Captures_1405F7E90   // vtable 0x000000014173B130
{
    void* Destroy(unsigned int nFlags) override;   // 0x00000001405D9350
    bool Invoke() override;   // 0x00000001405F7C00
    void MoveTo(void* pWhere) override;   // 0x00000001405F7BF0

    Callable_1405F7E90(Captures_1405F7E90&& t);
};

// 0x00000001405F7E90
Callable_1405F7E90::Callable_1405F7E90(Captures_1405F7E90&& t) : Captures_1405F7E90(static_cast<Captures_1405F7E90&&>(t))
{
}
