// Takes over the identity a response carries, then queues the follow-up job with a callback bound to this object.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct FunctionStorage
{
    unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

struct Owner_141121130;
struct FunctionImpl_141121C20 : FunctionImplBase
{
    Owner_141121130* pOwner;                        // 0x08

    FunctionImpl_141121C20(Owner_141121130* p) : pOwner(p) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x0000000141122680
    void GetTypeInfo() override;   // 0x000000014006C750
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141122660
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141122660
    void* GetCallable() override;   // 0x000000014005F300
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14008F8C0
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
    Function_14008F8C0(Owner_141121130* pOwner) : nValue(1)
    {
        ::new (this) FunctionImpl_141121C20(pOwner);
    }
    ~Function_14008F8C0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Message_141121130;
struct TextView_141121130;

// A generated protobuf (2.x) message.
struct Message_0000000141175800
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void* pMetadata;                                // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18

    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
    void CopyFrom(const Message_0000000141175800& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};

struct Response_141121C20
{
    char pad00[0x18];
    Message_0000000141175800* pIdentity;            // 0x18

    const Message_0000000141175800& identity() const;
};
extern void* Identity_default_instance_;   // 0x0000000141E0F938

inline const Message_0000000141175800& Response_141121C20::identity() const
{
    return pIdentity != nullptr ? *pIdentity : *static_cast<const Response_141121C20*>(Identity_default_instance_)->pIdentity;
}

struct Owner_141121130
{
    char pad00[0x28];
    Message_0000000141175800 tIdentity;             // 0x28

    void sub_0000000141121130(const Message_141121130& tMessage, const TextView_141121130& tText, Function_14008F8C0&& tCallback);   // 0x0000000141121130
    void OnResponse(const Response_141121C20& tResponse, const TextView_141121130& tText);
};

// 0x0000000141121C20
void Owner_141121130::OnResponse(const Response_141121C20& tResponse, const TextView_141121130& tText)
{
    tIdentity.CopyFrom(tResponse.identity());
    sub_0000000141121130(reinterpret_cast<const Message_141121130&>(tIdentity), tText, Function_14008F8C0(this));
}
