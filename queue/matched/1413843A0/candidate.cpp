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
struct Counts_1413843A0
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
struct Ref_1413843A0
{
    void* p;                                // 0x00
    Counts_1413843A0* pCounts;                        // 0x08

    __forceinline Ref_1413843A0(const Ref_1413843A0& o)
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

// Copied whole.
struct Block41
{
    unsigned short a[41];
};

struct Bound_1413843A0
{
    unsigned long long n08;
    unsigned long long n10;
    unsigned long long n18;
    Block32 t20;
    Ref_1413843A0 tFirst;
    Ref_1413843A0 tSecond;
    Block41 t80;

    __forceinline Bound_1413843A0(const Bound_1413843A0& o) : n08(o.n08), n10(o.n10), n18(o.n18), t20(o.t20), tFirst(o.tFirst), tSecond(o.tSecond), t80(o.t80) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_1413843A0 : FunctionImplBase
{
    Bound_1413843A0 tBound;                 // 0x08

    __forceinline Holder_1413843A0(const Bound_1413843A0& t) : tBound(t) {}
};

struct Impl_1413843A0 : Holder_1413843A0
{
    Impl_1413843A0(const Bound_1413843A0& t);
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141384730
    void Invoke() override;   // 0x0000000141383590
    void GetTypeInfo() override;   // 0x0000000140C9FD00
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141383470
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141383480
    void* GetCallable() override;   // 0x000000014005F300
};

// Constructor: copies the captures in.
// 0x00000001413843A0
Impl_1413843A0::Impl_1413843A0(const Bound_1413843A0& t) : Holder_1413843A0(t)
{
}

