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
struct Check_141114F60;
struct CheckImpl_141114F60;
struct Payload_1413832F0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Payload_1413832F0(Payload_1413832F0&& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    Payload_1413832F0(const Payload_1413832F0& tOther) : nValue(1)
    {
        sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue);
    }
    Payload_1413832F0(CheckImpl_141114F60*, Check_141114F60 tCallable);
    template <class Impl, class Callable>
    Payload_1413832F0(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008F8C0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Payload_1413832F0()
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
struct KeptCallback_141114F60
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141114F60(Payload_1413832F0&& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    KeptCallback_141114F60(const Payload_1413832F0& tOther) : nValue(1) { sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue); }
    KeptCallback_141114F60(KeptCallback_141114F60&& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_141114F60() { ((Payload_1413832F0*)this)->~Payload_1413832F0(); }
};

// The unknown fields start empty.
struct UnknownFields_141114F60 : ::google::protobuf::UnknownFieldSet
{
    __forceinline UnknownFields_141114F60() { *(void**)this = nullptr; }
};

// The typed MergeFrom, under the name its own unit gives the message.
struct Message_00000001412425C0
{
    void MergeFrom(const Message_00000001412425C0& from);   // 0x00000001412425C0
};

class FriendRequest_141114F60 : public ::google::protobuf::Message
{
public:
    UnknownFields_141114F60 _unknown_fields_;
    unsigned _has_bits_[1];
    mutable int _cached_size_;
    unsigned long long f_18;

    __forceinline FriendRequest_141114F60() { SharedCtor(); }
    __forceinline FriendRequest_141114F60(const FriendRequest_141114F60& from) { SharedCtor(); ((Message_00000001412425C0*)this)->MergeFrom((const Message_00000001412425C0&)from); }
    __forceinline void SharedCtor() { _cached_size_ = 0; f_18 = 0; memset(_has_bits_, 0, sizeof(_has_bits_)); }
    virtual ~FriendRequest_141114F60() {}   // 0x00000001412423A0
    FriendRequest_141114F60* New() const;   // 0x0000000141242410
    void Clear();   // 0x000000014071A780
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014071A7F0
    int ByteSize() const;   // 0x000000014071A990
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x000000014071A8D0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x000000014071A940
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x0000000141242480
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x0000000141242720

    void set_18(unsigned long long n)
    {
        _has_bits_[0] |= 1;
        f_18 = n;
    }
};

struct Owner_141114F60;
struct State_141114F60;

// Looks the entry up while the state is locked and says whether the request can go out now.
struct Check_141114F60
{
    Owner_141114F60* pOwner;                    // +0x00
    unsigned long long* pId;                    // +0x08
    bool* pReady;                               // +0x10
};
struct CheckImpl_141114F60 : FunctionImplBase, Check_141114F60
{
	CheckImpl_141114F60(Check_141114F60 tCallable) : Check_141114F60(tCallable) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
	void Invoke(void* pArgument) override;   // 0x000000014111C4D0
	void GetTypeInfo() override;   // 0x00000001400DD500
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C4A0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C4A0
	void* GetCallable() override;   // 0x000000014005F300
};

__forceinline Payload_1413832F0::Payload_1413832F0(CheckImpl_141114F60*, Check_141114F60 tCallable) : nValue(1)
{
    ::new (this) CheckImpl_141114F60(tCallable);
}

struct __declspec(align(8)) Pending_141114F60
{
    unsigned long long nId;                     // +0x00
    KeptCallback_141114F60 tCallback;           // +0x08

    Pending_141114F60(unsigned long long n, const Payload_1413832F0& f) : nId(n), tCallback(f) {}
    Pending_141114F60(Pending_141114F60&& o) : nId(o.nId), tCallback(static_cast<KeptCallback_141114F60&&>(o.tCallback)) {}
};
struct PendingImpl_141114F60 : FunctionImplBase, Pending_141114F60
{
	PendingImpl_141114F60(Pending_141114F60&& tCallable) : Pending_141114F60(static_cast<Pending_141114F60&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000140C81080
	void Invoke(void* pArgument) override;   // 0x000000014111C2D0
	void GetTypeInfo() override;   // 0x00000001404D55E0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C230
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C280
	void* GetCallable() override;   // 0x000000014005F300
};

// The request as the capture holds it on the stack: the same layout and vtable, no array member.
struct Kept_141114F60
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    unsigned long long f_18;                    // 0x18

    __forceinline Kept_141114F60(const FriendRequest_141114F60& from) : pVtbl(*(void** const*)&from), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = 0;
        ((Message_00000001412425C0*)this)->MergeFrom((const Message_00000001412425C0&)from);
    }
};

struct __declspec(align(8)) Call_141114F60
{
    Kept_141114F60 tRequest;                    // +0x00
    KeptCallback_141114F60 tCallback;           // +0x20
    Owner_141114F60* pOwner;                    // +0x48

    Call_141114F60(const FriendRequest_141114F60& m, Payload_1413832F0&& f, Owner_141114F60* p) : tRequest(m), tCallback(static_cast<Payload_1413832F0&&>(f)), pOwner(p) {}
    ~Call_141114F60();   // 0x0000000141115330
};
struct HeldCall_141114F60
{
    FriendRequest_141114F60 tRequest;          // +0x00
    KeptCallback_141114F60 tCallback;           // +0x20
    Owner_141114F60* pOwner;                    // +0x48

    HeldCall_141114F60(Call_141114F60&& o) : tRequest((const FriendRequest_141114F60&)o.tRequest), tCallback(static_cast<KeptCallback_141114F60&&>(o.tCallback)), pOwner(o.pOwner) {}
};
struct CallImpl_141114F60 : FunctionImplBase, HeldCall_141114F60
{
	CallImpl_141114F60(Call_141114F60&& tCallable) : HeldCall_141114F60(static_cast<Call_141114F60&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014111E120
	void Invoke(void* pArgument) override;   // 0x000000014111BD10
	void GetTypeInfo() override;   // 0x0000000140C10600
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C410
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C420
	void* GetCallable() override;   // 0x000000014005F300
};

struct Lock_141114F60
{
    _RTL_SRWLOCK* pLock;

    __forceinline Lock_141114F60(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    __forceinline ~Lock_141114F60() { ReleaseSRWLockExclusive(pLock); }
};

struct Array_C2D740;
void sub_0000000140C2D740(Array_C2D740* pArray, unsigned long long nCapacity);   // 0x0000000140C2D740

struct Jobs_141114F60
{
    Payload_1413832F0* pData;                  // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(const Payload_1413832F0& tJob)
    {
        if (nSize == nCapacity)
            sub_0000000140C2D740((Array_C2D740*)this, nCapacity + 1);
        ::new (pData + nSize) Payload_1413832F0(tJob);
        ++nSize;
    }
};

struct Service_141114F60
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_141114F60
{
    char aUnknown00[0x148];
    Service_141114F60* pService;                // 0x148
};
struct Client_141114F60
{
    char aUnknown00[0xB8];
    Services_141114F60* pServices;              // 0xB8
    char tContext[8];                           // 0xC0
};
struct String_14124AD70;
struct IMessage_14124AD70;
void sub_000000014124AD70(unsigned int nConnection, const String_14124AD70& sTarget, const IMessage_14124AD70* pRequest, const Payload_1413832F0& tCallback);   // 0x000000014124AD70

struct Owner_141114F60
{
    void* pUnknown00;                           // 0x000
    Client_141114F60* pClient;                  // 0x008
    char aUnknown10[0x380];                     // 0x010
    State_141114F60* pState;                    // 0x390
    _RTL_SRWLOCK tStateLock;                    // 0x398
    char aUnknown3A0[0x18];                     // 0x3A0
    _RTL_SRWLOCK tJobLock;                      // 0x3B8
    Jobs_141114F60 tJobs;                       // 0x3C0

    __forceinline void WithState(const Payload_1413832F0& tVisitor)
    {
        Lock_141114F60 tLock(&tStateLock);
        const_cast<Payload_1413832F0&>(tVisitor).Get()->Invoke(pState);
    }
    __forceinline void AddJob(const Payload_1413832F0& tJob)
    {
        Lock_141114F60 tLock(&tJobLock);
        tJobs.PushBack(tJob);
    }
    void sub_0000000141114F60(unsigned long long nId, Payload_1413832F0 tCallback);
};

// Sends a friends request for nId, or queues it when the state is not ready for it yet.
// 0x0000000141114F60
void Owner_141114F60::sub_0000000141114F60(unsigned long long nId, Payload_1413832F0 tCallback)
{
    bool bReady = true;
    __declspec(align(16)) Check_141114F60 tCheck = {this, &nId, &bReady};
    WithState(Payload_1413832F0((CheckImpl_141114F60*)nullptr, tCheck));
    if (!bReady)
    {
        Payload_1413832F0 tJob((PendingImpl_141114F60*)nullptr, Pending_141114F60(nId, tCallback));
        AddJob(tJob);
        return;
    }
    FriendRequest_141114F60 tRequest;
    tRequest.set_18(nId);
    {
        Payload_1413832F0 tJob((CallImpl_141114F60*)nullptr, Call_141114F60(tRequest, static_cast<Payload_1413832F0&&>(tCallback), this));
        sub_000000014124AD70(pClient->pServices->pService->nId, *(const String_14124AD70*)pClient->tContext, (const IMessage_14124AD70*)&tRequest, *(const Payload_1413832F0*)(&tJob));
    }
}
