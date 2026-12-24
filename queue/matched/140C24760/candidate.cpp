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

struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(Payload_14025E210&& other);   // 0x000000014025D300
};

struct Shared_140C24760
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_140C24760(Shared_140C24760&& other) : pObject(other.pObject), pCount(other.pCount)
    {
        other.pObject = nullptr;
        other.pCount = nullptr;
    }
};

struct Bound_140C24760
{
    Payload_14025E210 tPayload;             // 0x00
    Shared_140C24760 tShared;               // 0xB8
    bool bFlag;                             // 0xC8
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_140C24760 : FunctionImplBase
{
    Bound_140C24760 tBound;                // 0x08

    __forceinline Holder_140C24760(Bound_140C24760&& t) : tBound(static_cast<Bound_140C24760&&>(t)) {}
};

struct Impl_140C24760 : Holder_140C24760
{
    Impl_140C24760(Bound_140C24760&& t);
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140C248E0
    void Invoke() override;                 // 0x0000000140C24210
    void GetTypeInfo() override;            // 0x0000000140C241F0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C24140
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C24150
    void* GetCallable() override;           // 0x000000014005F0E0
};

// Moves the captures into a new callable: a payload, a shared pointer and a flag.
// 0x0000000140C24760
Impl_140C24760::Impl_140C24760(Bound_140C24760&& t) : Holder_140C24760(static_cast<Bound_140C24760&&>(t))
{
}
