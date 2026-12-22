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
struct Counts_141383D10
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
struct Ref_141383D10
{
    void* p;                                // 0x00
    Counts_141383D10* pCounts;                        // 0x08

    __forceinline Ref_141383D10(const Ref_141383D10& o)
    {
        p = o.p;
        pCounts = o.pCounts;
        if (pCounts)
            if (!pCounts->TryAdd())
                p = nullptr;
    }
};

struct Bound_141383D10
{
    unsigned long long n08;
    unsigned long long n10;
    Ref_141383D10 tRef;

    __forceinline Bound_141383D10(const Bound_141383D10& o) : n08(o.n08), n10(o.n10), tRef(o.tRef) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_141383D10 : FunctionImplBase
{
    Bound_141383D10 tBound;                 // 0x08

    __forceinline Holder_141383D10(const Bound_141383D10& t) : tBound(t) {}
};

struct Impl_141383D10 : Holder_141383D10
{
    __forceinline Impl_141383D10(const Bound_141383D10& t) : Holder_141383D10(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001407BC7E0
    void Invoke() override;   // 0x0000000141383D80
    void GetTypeInfo() override;   // 0x000000014006C9D0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141383CC0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F300
};

// Copies the callable into tWhere with its captures.
// 0x0000000141383D10
FunctionImplBase* Impl_141383D10::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_141383D10(tBound);
}

