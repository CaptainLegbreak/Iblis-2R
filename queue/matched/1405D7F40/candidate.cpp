// The move constructor of a callable: what it captured is moved over, except for the weakly held object.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// The counts of a shared object.
struct RefCount_1405D7F40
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
struct SharedRef_1405D7F40
{
    void* pObject;               // 0x00
    RefCount_1405D7F40* pRefCount;   // 0x08

    SharedRef_1405D7F40(const SharedRef_1405D7F40& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef_1405D7F40(SharedRef_1405D7F40&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
};

// A pointer that is moved, not copied.
struct Owned_1405D7F40
{
    void* p;

    Owned_1405D7F40(Owned_1405D7F40&& t) : p(t.p) { t.p = nullptr; }
};

struct Captures_1405D7F40
{
    SharedRef_1405D7F40 tFirst;     // 0x00
    SharedRef_1405D7F40 tSecond;    // 0x10

    Captures_1405D7F40(Captures_1405D7F40&& t)
        : tFirst(static_cast<SharedRef_1405D7F40&&>(t.tFirst)), tSecond(t.tSecond)
    {
    }
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects.
struct CallableBase_1405D7F40   // vtable 0x0000000141717B20
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual bool Invoke() = 0;
    virtual void MoveTo(void* pWhere) = 0;
};

struct Callable_1405D7F40 : CallableBase_1405D7F40, Captures_1405D7F40   // vtable 0x00000001417395B0
{
    void* Destroy(unsigned int nFlags) override;   // 0x00000001405D9350
    bool Invoke() override;   // 0x00000001405D08D0
    void MoveTo(void* pWhere) override;   // 0x00000001405D08C0

    Callable_1405D7F40(Captures_1405D7F40&& t);
};

// 0x00000001405D7F40
Callable_1405D7F40::Callable_1405D7F40(Captures_1405D7F40&& t) : Captures_1405D7F40(static_cast<Captures_1405D7F40&&>(t))
{
}
