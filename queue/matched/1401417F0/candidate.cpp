#include <new>
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// A callable: empty (1) until the other's content is moved in.
struct Function_1401417F0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    __forceinline Function_1401417F0(Function_1401417F0&& other) : nValue(1) { sub_000000014007FF80(&nValue, &other.nValue); }
};

struct Shared_1401417F0
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_1401417F0(Shared_1401417F0&& other) : pObject(other.pObject), pCount(other.pCount)
    {
        other.pObject = nullptr;
        other.pCount = nullptr;
    }
};

struct Bound_1401417F0
{
    Function_1401417F0 tFunction;           // 0x00
    void* pOwner;                           // 0x28
    Shared_1401417F0 tShared;               // 0x30
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_1401417F0 : FunctionImplBase
{
    Bound_1401417F0 tBound;                // 0x08

    __forceinline Holder_1401417F0(Bound_1401417F0&& t) : tBound(static_cast<Bound_1401417F0&&>(t)) {}
};

struct Impl_1401417F0 : Holder_1401417F0
{
    Impl_1401417F0(Bound_1401417F0&& t);
    void* Destroy(unsigned int nFlags) override;   // 0x00000001401419C0
    void Invoke() override;                 // 0x0000000140141750
    void GetTypeInfo() override;            // 0x0000000140141730
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140141680
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140141690
    void* GetCallable() override;           // 0x000000014005F0E0
};

// Moves the captures into a new callable: a function, its owner and a shared pointer.
// 0x00000001401417F0
Impl_1401417F0::Impl_1401417F0(Bound_1401417F0&& t) : Holder_1401417F0(static_cast<Bound_1401417F0&&>(t))
{
}
