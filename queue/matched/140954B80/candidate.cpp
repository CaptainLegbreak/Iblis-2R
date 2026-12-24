// The move constructor of a callable: what it captured is moved over, except for the weakly held object.
#include <atomic>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// The counts of a shared object.
struct RefCount_140954B80
{
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;    // 0x08
    long nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
};

// A shared reference; a copy of one whose object is gone is empty.
struct SharedRef_140954B80
{
    void* pObject;               // 0x00
    RefCount_140954B80* pRefCount;   // 0x08

    SharedRef_140954B80(const SharedRef_140954B80& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef_140954B80(SharedRef_140954B80&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
};

// A pointer that is moved, not copied.
struct Owned_140954B80
{
    void* p;

    Owned_140954B80(Owned_140954B80&& t) : p(t.p) { t.p = nullptr; }
};

struct Third_140954B80
{
    void* p;
    void* Release() { void* q = p; p = nullptr; return q; }
};

struct Captures_140954B80
{
    Owned_140954B80 tFirst;         // 0x00
    SharedRef_140954B80 tSecond;    // 0x08
    Third_140954B80 tThird;         // 0x18

    Captures_140954B80(Captures_140954B80&& t)
        : tFirst(static_cast<Owned_140954B80&&>(t.tFirst)), tSecond(t.tSecond)
    {
        tThird.p = t.tThird.p;
        t.tThird.p = nullptr;
    }
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

// The interface of the function objects.
struct CallableBase_140954B80   // vtable 0x0000000141717B20
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual bool Invoke() = 0;
    virtual void MoveTo(void* pWhere) = 0;
};

struct Callable_140954B80 : CallableBase_140954B80, Captures_140954B80   // vtable 0x000000014175E370
{
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140954C50
    bool Invoke() override;   // 0x0000000140954A80
    void MoveTo(void* pWhere) override;   // 0x0000000140954A70

    Callable_140954B80(Captures_140954B80&& t);
};

// 0x0000000140954B80
Callable_140954B80::Callable_140954B80(Captures_140954B80&& t) : Captures_140954B80(static_cast<Captures_140954B80&&>(t))
{
}
