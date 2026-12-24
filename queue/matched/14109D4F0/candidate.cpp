// Takes over the identity a response carries, then queues the follow-up job with a callback bound to this object.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct FunctionStorage
{
    unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

struct Owner_14109CA00;
struct FunctionImpl_14109D4F0 : FunctionImplBase
{
    Owner_14109CA00* pOwner;                        // 0x08

    FunctionImpl_14109D4F0(Owner_14109CA00* p) : pOwner(p) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x000000014109DF50
    void GetTypeInfo() override;   // 0x000000014006C750
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014109DF30
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014109DF30
    void* GetCallable() override;   // 0x000000014005F0E0
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14007FF80
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;
    };
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return bHeap ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007FF80(Owner_14109CA00* pOwner) : nValue(1)
    {
        ::new (this) FunctionImpl_14109D4F0(pOwner);
    }
    ~Function_14007FF80()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Message_14109CA00;
struct TextView_14109CA00;

// A generated protobuf (2.x) message.
struct Message_00000001410F1350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void* pMetadata;                                // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
    void CopyFrom(const Message_00000001410F1350& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Response_14109D4F0
{
    char pad00[0x18];
    Message_00000001410F1350* pIdentity;            // 0x18

    const Message_00000001410F1350& identity() const;
};
extern void* Identity_default_instance_;   // 0x0000000141D20718

inline const Message_00000001410F1350& Response_14109D4F0::identity() const
{
    return pIdentity != nullptr ? *pIdentity : *static_cast<const Response_14109D4F0*>(Identity_default_instance_)->pIdentity;
}

struct Owner_14109CA00
{
    char pad00[0x28];
    Message_00000001410F1350 tIdentity;             // 0x28

    void sub_000000014109CA00(const Message_14109CA00& tMessage, const TextView_14109CA00& tText, Function_14007FF80&& tCallback);   // 0x000000014109CA00
    void OnResponse(const Response_14109D4F0& tResponse, const TextView_14109CA00& tText);
};

// 0x000000014109D4F0
void Owner_14109CA00::OnResponse(const Response_14109D4F0& tResponse, const TextView_14109CA00& tText)
{
    tIdentity.CopyFrom(tResponse.identity());
    sub_000000014109CA00(reinterpret_cast<const Message_14109CA00&>(tIdentity), tText, Function_14007FF80(this));
}
