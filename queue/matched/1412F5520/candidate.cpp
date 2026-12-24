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
struct Counts_1412F5520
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
struct Ref_1412F5520
{
    void* p;                                // 0x00
    Counts_1412F5520* pCounts;                        // 0x08

    __forceinline Ref_1412F5520(const Ref_1412F5520& o)
    {
        p = o.p;
        pCounts = o.pCounts;
        if (pCounts)
            if (!pCounts->TryAdd())
                p = nullptr;
    }
};

struct Bound_1412F5520
{
    unsigned long long n08;
    unsigned long long n10;
    Ref_1412F5520 tRef;

    __forceinline Bound_1412F5520(const Bound_1412F5520& o) : n08(o.n08), n10(o.n10), tRef(o.tRef) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_1412F5520 : FunctionImplBase
{
    Bound_1412F5520 tBound;                 // 0x08

    __forceinline Holder_1412F5520(const Bound_1412F5520& t) : tBound(t) {}
};

struct Impl_1412F5520 : Holder_1412F5520
{
    __forceinline Impl_1412F5520(const Bound_1412F5520& t) : Holder_1412F5520(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014074C970
    void Invoke() override;   // 0x00000001412F5590
    void GetTypeInfo() override;   // 0x0000000140066FD0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001412F54D0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F0E0
};

// Copies the callable into tWhere with its captures.
// 0x00000001412F5520
FunctionImplBase* Impl_1412F5520::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_1412F5520(tBound);
}

