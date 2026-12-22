extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

#include <new>
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};

#include <atomic>
struct Counts_141383AE0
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
struct Ref_141383AE0
{
    void* p;                                // 0x00
    Counts_141383AE0* pCounts;                        // 0x08

    __forceinline Ref_141383AE0(const Ref_141383AE0& o)
    {
        p = o.p;
        pCounts = o.pCounts;
        if (pCounts)
            if (!pCounts->TryAdd())
                p = nullptr;
    }
};

// Copied whole.
struct Block9
{
    unsigned short a[9];
};

struct Bound_141383AE0
{
    Ref_141383AE0 tRef08;
    unsigned long long n18;
    unsigned long long n20;
    Block9 t28;
    Ref_141383AE0 tRef;

    __forceinline Bound_141383AE0(const Bound_141383AE0& o) : tRef08(o.tRef08), n18(o.n18), n20(o.n20), t28(o.t28), tRef(o.tRef) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_141383AE0 : FunctionImplBase
{
    Bound_141383AE0 tBound;                 // 0x08

    __forceinline Holder_141383AE0(const Bound_141383AE0& t) : tBound(t) {}
};

struct Impl_141383AE0 : Holder_141383AE0
{
    __forceinline Impl_141383AE0(const Bound_141383AE0& t) : Holder_141383AE0(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141384530
    void Invoke() override;   // 0x0000000141383B90
    void GetTypeInfo() override;   // 0x0000000140A5C7A0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141383AD0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F300
};

// Copies the callable into tWhere with its captures.
// 0x0000000141383AE0
FunctionImplBase* Impl_141383AE0::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_141383AE0(tBound);
}

