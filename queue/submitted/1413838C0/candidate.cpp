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
struct Counts_1413838C0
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
struct Ref_1413838C0
{
    void* p;                                // 0x00
    Counts_1413838C0* pCounts;                        // 0x08

    __forceinline Ref_1413838C0(const Ref_1413838C0& o) : p(o.p), pCounts(o.pCounts)
    {
        if (pCounts && !pCounts->TryAdd())
            p = nullptr;
    }
};

// Copied whole.
struct Block9
{
    unsigned short a[9];
};

struct Bound_1413838C0
{
    unsigned long long n08;
    unsigned long long n10;
    unsigned long long n18;
    Block9 t20;
    Ref_1413838C0 tRef;

    __forceinline Bound_1413838C0(const Bound_1413838C0& o) : n08(o.n08), n10(o.n10), n18(o.n18), t20(o.t20), tRef(o.tRef) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_1413838C0 : FunctionImplBase
{
    Bound_1413838C0 tBound;                 // 0x08

    __forceinline Holder_1413838C0(const Bound_1413838C0& t) : tBound(t) {}
};

struct Impl_1413838C0 : Holder_1413838C0
{
    __forceinline Impl_1413838C0(const Bound_1413838C0& t) : Holder_1413838C0(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141384610
    void Invoke() override;   // 0x0000000141383940
    void GetTypeInfo() override;   // 0x000000014016FC70
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001413838B0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F300
};

// Copies the callable into tWhere with its captures.
// 0x00000001413838C0
FunctionImplBase* Impl_1413838C0::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_1413838C0(tBound);
}

