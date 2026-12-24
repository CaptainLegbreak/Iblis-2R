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
struct Counts_1412F5170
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
struct Ref_1412F5170
{
    void* p;                                // 0x00
    Counts_1412F5170* pCounts;                        // 0x08

    __forceinline Ref_1412F5170(const Ref_1412F5170& o) : p(o.p), pCounts(o.pCounts)
    {
        if (pCounts && !pCounts->TryAdd())
            p = nullptr;
    }
};

// Copied whole.
struct Block19
{
    unsigned short a[19];
};

struct BlockX
{
    unsigned long long a[2];
};

struct Bound_1412F5170
{
    Ref_1412F5170 tRef08;
    unsigned long long n18;
    unsigned long long n20;
    Block19 t28;
    Ref_1412F5170 tRef;
    BlockX tLast;

    __forceinline Bound_1412F5170(const Bound_1412F5170& o) : tRef08(o.tRef08), n18(o.n18), n20(o.n20), t28(o.t28), tRef(o.tRef), tLast(o.tLast) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_1412F5170 : FunctionImplBase
{
    Bound_1412F5170 tBound;                 // 0x08

    __forceinline Holder_1412F5170(const Bound_1412F5170& t) : tBound(t) {}
};

struct Impl_1412F5170 : Holder_1412F5170
{
    __forceinline Impl_1412F5170(const Bound_1412F5170& t) : Holder_1412F5170(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001412F5DB0
    void Invoke() override;   // 0x00000001412F5230
    void GetTypeInfo() override;   // 0x0000000140BF1E70
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001412F5160
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F0E0
};

// Copies the callable into tWhere with its captures.
// 0x00000001412F5170
FunctionImplBase* Impl_1412F5170::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_1412F5170(tBound);
}

