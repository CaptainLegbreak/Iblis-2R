#include <new>
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// A callable: empty (1) until the other's content is moved in.
struct Function_14016FD30
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    __forceinline Function_14016FD30(Function_14016FD30&& other) : nValue(1) { sub_000000014008F8C0(&nValue, &other.nValue); }
};

struct Shared_14016FD30
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_14016FD30(Shared_14016FD30&& other) : pObject(other.pObject), pCount(other.pCount)
    {
        other.pObject = nullptr;
        other.pCount = nullptr;
    }
};

struct Bound_14016FD30
{
    Function_14016FD30 tFunction;           // 0x00
    void* pOwner;                           // 0x28
    Shared_14016FD30 tShared;               // 0x30
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_14016FD30 : FunctionImplBase
{
    Bound_14016FD30 tBound;                // 0x08

    __forceinline Holder_14016FD30(Bound_14016FD30&& t) : tBound(static_cast<Bound_14016FD30&&>(t)) {}
};

struct Impl_14016FD30 : Holder_14016FD30
{
    Impl_14016FD30(Bound_14016FD30&& t);
    void* Destroy(unsigned int nFlags) override;   // 0x000000014016FF00
    void Invoke() override;                 // 0x000000014016FC90
    void GetTypeInfo() override;            // 0x000000014016FC70
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014016FBC0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014016FBD0
    void* GetCallable() override;           // 0x000000014005F300
};

// Moves the captures into a new callable: a function, its owner and a shared pointer.
// 0x000000014016FD30
Impl_14016FD30::Impl_14016FD30(Bound_14016FD30&& t) : Holder_14016FD30(static_cast<Bound_14016FD30&&>(t))
{
}
