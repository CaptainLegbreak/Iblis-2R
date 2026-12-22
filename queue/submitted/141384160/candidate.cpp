extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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
struct Counts_141384160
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
struct Ref_141384160
{
    void* p;                                // 0x00
    Counts_141384160* pCounts;                        // 0x08

    __forceinline Ref_141384160(const Ref_141384160& o) : p(o.p), pCounts(o.pCounts)
    {
        if (pCounts && !pCounts->TryAdd())
            p = nullptr;
    }
};

// Copied whole.
struct Block33
{
    unsigned short a[33];
};

struct Bound_141384160
{
    Ref_141384160 tRef08;
    unsigned long long n18;
    unsigned long long n20;
    Block33 t28;
    Ref_141384160 tRef;

    __forceinline Bound_141384160(const Bound_141384160& o) : tRef08(o.tRef08), n18(o.n18), n20(o.n20), t28(o.t28), tRef(o.tRef) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_141384160 : FunctionImplBase
{
    Bound_141384160 tBound;                 // 0x08

    __forceinline Holder_141384160(const Bound_141384160& t) : tBound(t) {}
};

struct Impl_141384160 : Holder_141384160
{
    Impl_141384160(const Bound_141384160& t);
    void* Destroy(unsigned int nFlags) override;   // 0x00000001413846C0
    void Invoke() override;   // 0x00000001413838A0
    void GetTypeInfo() override;   // 0x0000000140C6B500
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001413837C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001413837D0
    void* GetCallable() override;   // 0x000000014005F300
};

// Constructor: copies the captures in.
// 0x0000000141384160
Impl_141384160::Impl_141384160(const Bound_141384160& t) : Holder_141384160(t)
{
}

