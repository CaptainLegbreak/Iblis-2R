extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

#include <new>
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};

#include <atomic>
struct Counts_1412F4C90
{
    void* pVtbl;                            // 0x00
    std::atomic<int> nUses;                 // 0x08

    __forceinline bool TryAdd()
    {
        int n = nUses.load(std::memory_order_relaxed);
        while (n != 0)
        {
            if (nUses.compare_exchange_weak(n, n + 1))
                return true;
        }
        return false;
    }
};
// A pointer with its shared counts: a copy takes a use, and is empty when the object has already gone.
struct Ref_1412F4C90
{
    void* p;                                // 0x00
    Counts_1412F4C90* pCounts;                        // 0x08

    __forceinline Ref_1412F4C90(const Ref_1412F4C90& o)
    {
        p = o.p;
        pCounts = o.pCounts;
        if (pCounts)
            if (!pCounts->TryAdd())
                p = nullptr;
    }
};

// Copied whole.
struct Block32
{
    unsigned short a[32];
};
struct Block41
{
    unsigned short a[41];
};

struct Bound_1412F4C90
{
    unsigned long long n08;                 // 0x08 in the callable
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    Block32 t20;                            // 0x20
    Ref_1412F4C90 tFirst;                   // 0x60
    Ref_1412F4C90 tSecond;                  // 0x70
    Block41 t80;                            // 0x80

    __forceinline Bound_1412F4C90(const Bound_1412F4C90& o) : n08(o.n08), n10(o.n10), n18(o.n18), t20(o.t20), tFirst(o.tFirst), tSecond(o.tSecond), t80(o.t80) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_1412F4C90 : FunctionImplBase
{
    Bound_1412F4C90 tBound;                 // 0x08

    __forceinline Holder_1412F4C90(const Bound_1412F4C90& t) : tBound(t) {}
};

struct Impl_1412F4C90 : Holder_1412F4C90
{
    __forceinline Impl_1412F4C90(const Bound_1412F4C90& t) : Holder_1412F4C90(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001412F5F40
    void Invoke() override;   // 0x00000001412F4DA0
    void GetTypeInfo() override;   // 0x0000000140C241F0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001412F4C80
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F0E0
};

// Copies the callable into tWhere with its captures.
// 0x00000001412F4C90
FunctionImplBase* Impl_1412F4C90::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_1412F4C90(tBound);
}

