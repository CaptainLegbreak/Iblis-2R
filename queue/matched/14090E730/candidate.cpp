// The move constructor of a callable: what it captured is moved over, except for the weakly held object.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// The counts of a shared object.
struct RefCount_14090E730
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
struct SharedRef_14090E730
{
    void* pObject;               // 0x00
    RefCount_14090E730* pRefCount;   // 0x08

    SharedRef_14090E730(const SharedRef_14090E730& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef_14090E730(SharedRef_14090E730&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
};

// A pointer that is moved, not copied.
struct Owned_14090E730
{
    void* p;

    Owned_14090E730(Owned_14090E730&& t) : p(t.p) { t.p = nullptr; }
};

struct Captures_14090E730
{
    Owned_14090E730 tFirst;         // 0x00
    SharedRef_14090E730 tSecond;    // 0x08
    int nThird;             // 0x18

    Captures_14090E730(Captures_14090E730&& t)
        : tFirst(static_cast<Owned_14090E730&&>(t.tFirst)), tSecond(t.tSecond), nThird(t.nThird)
    {
    }
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects.
struct CallableBase_14090E730   // vtable 0x0000000141717B20
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual bool Invoke() = 0;
    virtual void MoveTo(void* pWhere) = 0;
};

struct Callable_14090E730 : CallableBase_14090E730, Captures_14090E730   // vtable 0x000000014175C760
{
    void* Destroy(unsigned int nFlags) override;   // 0x000000014090E800
    bool Invoke() override;   // 0x000000014090E670
    void MoveTo(void* pWhere) override;   // 0x000000014090E660

    Callable_14090E730(Captures_14090E730&& t);
};

// 0x000000014090E730
Callable_14090E730::Callable_14090E730(Captures_14090E730&& t) : Captures_14090E730(static_cast<Captures_14090E730&&>(t))
{
}
