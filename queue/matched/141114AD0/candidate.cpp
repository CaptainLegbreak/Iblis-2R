#include <new>
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* AllocPayload_14008F8C0(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
	virtual void Invoke(void* pArgument) = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Check_141114AD0;
struct CheckImpl_141114AD0;
struct Function_14008F8C0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(Function_14008F8C0&& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    Function_14008F8C0(const Function_14008F8C0& tOther) : nValue(1)
    {
        sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue);
    }
    Function_14008F8C0(CheckImpl_141114AD0*, Check_141114AD0 tCallable);
    template <class Impl, class Callable>
    Function_14008F8C0(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008F8C0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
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

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
// The callback as a call keeps it.
struct KeptCallback_141114AD0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141114AD0(Function_14008F8C0&& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    KeptCallback_141114AD0(const Function_14008F8C0& tOther) : nValue(1) { sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue); }
    KeptCallback_141114AD0(KeptCallback_141114AD0&& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_141114AD0() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// The unknown fields start empty.
struct UnknownFields_141114AD0 : ::google::protobuf::UnknownFieldSet
{
    __forceinline UnknownFields_141114AD0() { *(void**)this = nullptr; }
};

// The typed MergeFrom, under the name its own unit gives the message.
struct Message_00000001412421E0
{
    void MergeFrom(const Message_00000001412421E0& from);   // 0x00000001412421E0
};

class FriendRequest_141114AD0;
// Internal linkage: the pointer is this unit's own.
static FriendRequest_141114AD0* default_instance_;   // 0x0000000141E100A8

class FriendRequest_141114AD0 : public ::google::protobuf::Message
{
public:
    UnknownFields_141114AD0 _unknown_fields_;
    unsigned _has_bits_[1];
    mutable int _cached_size_;
    unsigned long long f_18;
    ::google::protobuf::Message* f_20;

    __forceinline FriendRequest_141114AD0() { SharedCtor(); }
    __forceinline FriendRequest_141114AD0(const FriendRequest_141114AD0& from) { SharedCtor(); ((Message_00000001412421E0*)this)->MergeFrom((const Message_00000001412421E0&)from); }
    __forceinline void SharedCtor() { _cached_size_ = 0; f_18 = 0; f_20 = nullptr; memset(_has_bits_, 0, sizeof(_has_bits_)); }
    virtual ~FriendRequest_141114AD0() { if (this != default_instance_) delete f_20; }   // 0x0000000141241AB0   // 0x0000000141241AB0
    FriendRequest_141114AD0* New() const;   // 0x0000000141241B40
    void Clear();   // 0x0000000141241BB0
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141241C80
    int ByteSize() const;   // 0x0000000141241F70
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x0000000141241DB0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x0000000141241EA0
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x00000001412420A0
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x0000000141242370

    void set_18(unsigned long long n)
    {
        _has_bits_[0] |= 1;
        f_18 = n;
    }
};

struct Owner_141114AD0;
struct State_141114AD0;

// Looks the entry up while the state is locked and says whether the request can go out now.
struct Check_141114AD0
{
    Owner_141114AD0* pOwner;                    // +0x00
    unsigned long long* pId;                    // +0x08
    bool* pReady;                               // +0x10
};
struct CheckImpl_141114AD0 : FunctionImplBase, Check_141114AD0
{
	CheckImpl_141114AD0(Check_141114AD0 tCallable) : Check_141114AD0(tCallable) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
	void Invoke(void* pArgument) override;   // 0x000000014111C4D0
	void GetTypeInfo() override;   // 0x00000001400DD500
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C4A0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C4A0
	void* GetCallable() override;   // 0x000000014005F300
};

__forceinline Function_14008F8C0::Function_14008F8C0(CheckImpl_141114AD0*, Check_141114AD0 tCallable) : nValue(1)
{
    ::new (this) CheckImpl_141114AD0(tCallable);
}

struct __declspec(align(8)) Pending_141114AD0
{
    unsigned long long nId;                     // +0x00
    KeptCallback_141114AD0 tCallback;           // +0x08

    Pending_141114AD0(unsigned long long n, const Function_14008F8C0& f) : nId(n), tCallback(f) {}
    Pending_141114AD0(Pending_141114AD0&& o) : nId(o.nId), tCallback(static_cast<KeptCallback_141114AD0&&>(o.tCallback)) {}
};
struct PendingImpl_141114AD0 : FunctionImplBase, Pending_141114AD0
{
	PendingImpl_141114AD0(Pending_141114AD0&& tCallable) : Pending_141114AD0(static_cast<Pending_141114AD0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000140C81080
	void Invoke(void* pArgument) override;   // 0x000000014111C2D0
	void GetTypeInfo() override;   // 0x00000001404D55E0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C230
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C280
	void* GetCallable() override;   // 0x000000014005F300
};

// The request as the capture holds it on the stack: the same layout and vtable, no array member.
struct Kept_141114AD0
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    unsigned long long f_18;                    // 0x18
    void* f_20;                                 // 0x20

    __forceinline Kept_141114AD0(const FriendRequest_141114AD0& from) : pVtbl(*(void** const*)&from), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = 0;
        f_20 = nullptr;
        ((Message_00000001412421E0*)this)->MergeFrom((const Message_00000001412421E0&)from);
    }
};

struct __declspec(align(8)) Call_141114AD0
{
    Kept_141114AD0 tRequest;                    // +0x00
    KeptCallback_141114AD0 tCallback;           // +0x28
    Owner_141114AD0* pOwner;                    // +0x50

    Call_141114AD0(const FriendRequest_141114AD0& m, Function_14008F8C0&& f, Owner_141114AD0* p) : tRequest(m), tCallback(static_cast<Function_14008F8C0&&>(f)), pOwner(p) {}
    ~Call_141114AD0();   // 0x0000000141114EE0
};
struct HeldCall_141114AD0
{
    FriendRequest_141114AD0 tRequest;          // +0x00
    KeptCallback_141114AD0 tCallback;           // +0x28
    Owner_141114AD0* pOwner;                    // +0x50

    HeldCall_141114AD0(Call_141114AD0&& o) : tRequest((const FriendRequest_141114AD0&)o.tRequest), tCallback(static_cast<KeptCallback_141114AD0&&>(o.tCallback)), pOwner(o.pOwner) {}
};
struct CallImpl_141114AD0 : FunctionImplBase, HeldCall_141114AD0
{
	CallImpl_141114AD0(Call_141114AD0&& tCallable) : HeldCall_141114AD0(static_cast<Call_141114AD0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014111E0B0
	void Invoke(void* pArgument) override;   // 0x000000014111C5C0
	void GetTypeInfo() override;   // 0x0000000140C6B880
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C520
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C530
	void* GetCallable() override;   // 0x000000014005F300
};

struct Lock_141114AD0
{
    _RTL_SRWLOCK* pLock;

    __forceinline Lock_141114AD0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    __forceinline ~Lock_141114AD0() { ReleaseSRWLockExclusive(pLock); }
};

struct Array_C2D740;
void sub_0000000140C2D740(Array_C2D740* pArray, unsigned long long nCapacity);   // 0x0000000140C2D740

struct Jobs_141114AD0
{
    Function_14008F8C0* pData;                  // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(const Function_14008F8C0& tJob)
    {
        if (nSize == nCapacity)
            sub_0000000140C2D740((Array_C2D740*)this, nCapacity + 1);
        ::new (pData + nSize) Function_14008F8C0(tJob);
        ++nSize;
    }
};

struct Service_141114AD0
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_141114AD0
{
    char aUnknown00[0x148];
    Service_141114AD0* pService;                // 0x148
};
struct Client_141114AD0
{
    char aUnknown00[0xB8];
    Services_141114AD0* pServices;              // 0xB8
    char tContext[8];                           // 0xC0
};
struct String_14124A730;
struct IMessage_14124A730;
struct Payload_1413832F0;
void sub_000000014124A730(unsigned int, String_14124A730 const&, IMessage_14124A730 const*, Payload_1413832F0 const&);   // 0x000000014124A730

struct Owner_141114AD0
{
    void* pUnknown00;                           // 0x000
    Client_141114AD0* pClient;                  // 0x008
    char aUnknown10[0x380];                     // 0x010
    State_141114AD0* pState;                    // 0x390
    _RTL_SRWLOCK tStateLock;                    // 0x398
    char aUnknown3A0[0x18];                     // 0x3A0
    _RTL_SRWLOCK tJobLock;                      // 0x3B8
    Jobs_141114AD0 tJobs;                       // 0x3C0

    __forceinline void WithState(const Function_14008F8C0& tVisitor)
    {
        Lock_141114AD0 tLock(&tStateLock);
        const_cast<Function_14008F8C0&>(tVisitor).Get()->Invoke(pState);
    }
    __forceinline void AddJob(const Function_14008F8C0& tJob)
    {
        Lock_141114AD0 tLock(&tJobLock);
        tJobs.PushBack(tJob);
    }
    void sub_0000000141114AD0(unsigned long long nId, Function_14008F8C0 tCallback);
};

// Sends a friends request for nId, or queues it when the state is not ready for it yet.
// 0x0000000141114AD0
void Owner_141114AD0::sub_0000000141114AD0(unsigned long long nId, Function_14008F8C0 tCallback)
{
    bool bReady = true;
    __declspec(align(16)) Check_141114AD0 tCheck = {this, &nId, &bReady};
    WithState(Function_14008F8C0((CheckImpl_141114AD0*)nullptr, tCheck));
    if (!bReady)
    {
        Function_14008F8C0 tJob((PendingImpl_141114AD0*)nullptr, Pending_141114AD0(nId, tCallback));
        AddJob(tJob);
        return;
    }
    FriendRequest_141114AD0 tRequest;
    tRequest.set_18(nId);
    {
        Function_14008F8C0 tJob((CallImpl_141114AD0*)nullptr, Call_141114AD0(tRequest, static_cast<Function_14008F8C0&&>(tCallback), this));
        sub_000000014124A730(pClient->pServices->pService->nId, reinterpret_cast<String_14124A730 const&>(pClient->tContext), reinterpret_cast<IMessage_14124A730 const*>(&tRequest), reinterpret_cast<Payload_1413832F0 const&>(tJob));
    }
}
