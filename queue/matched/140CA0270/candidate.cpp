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

struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(Payload_1402A5F60&& other);   // 0x00000001402A5050
};

struct Shared_140CA0270
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_140CA0270(Shared_140CA0270&& other) : pObject(other.pObject), pCount(other.pCount)
    {
        other.pObject = nullptr;
        other.pCount = nullptr;
    }
};

struct Bound_140CA0270
{
    Payload_1402A5F60 tPayload;             // 0x00
    Shared_140CA0270 tShared;               // 0xB8
    bool bFlag;                             // 0xC8
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_140CA0270 : FunctionImplBase
{
    Bound_140CA0270 tBound;                // 0x08

    __forceinline Holder_140CA0270(Bound_140CA0270&& t) : tBound(static_cast<Bound_140CA0270&&>(t)) {}
};

struct Impl_140CA0270 : Holder_140CA0270
{
    Impl_140CA0270(Bound_140CA0270&& t);
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140CA03F0
    void Invoke() override;                 // 0x0000000140C9FD20
    void GetTypeInfo() override;            // 0x0000000140C9FD00
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C9FC50
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C9FC60
    void* GetCallable() override;           // 0x000000014005F300
};

// Moves the captures into a new callable: a payload, a shared pointer and a flag.
// 0x0000000140CA0270
Impl_140CA0270::Impl_140CA0270(Bound_140CA0270&& t) : Holder_140CA0270(static_cast<Bound_140CA0270&&>(t))
{
}
