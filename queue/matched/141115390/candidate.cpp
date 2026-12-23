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
struct Check_141115390;
struct CheckImpl_141115390;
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
    Payload_1413832F0(CheckImpl_141115390*, Check_141115390 tCallable);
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
struct KeptCallback_141115390
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141115390(Payload_1413832F0&& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    KeptCallback_141115390(const Payload_1413832F0& tOther) : nValue(1) { sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue); }
    KeptCallback_141115390(KeptCallback_141115390&& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_141115390() { ((Payload_1413832F0*)this)->~Payload_1413832F0(); }
};

// The unknown fields start empty.
struct UnknownFields_141115390 : ::google::protobuf::UnknownFieldSet
{
    __forceinline UnknownFields_141115390() { *(void**)this = nullptr; }
};

// The typed MergeFrom, under the name its own unit gives the message.
struct Message_00000001412416D0
{
    void MergeFrom(const Message_00000001412416D0& from);   // 0x00000001412416D0
};

class FriendRequest_141115390 : public ::google::protobuf::Message
{
public:
    UnknownFields_141115390 _unknown_fields_;
    unsigned _has_bits_[1];
    mutable int _cached_size_;
    unsigned long long f_18;

    __forceinline FriendRequest_141115390() { SharedCtor(); }
    __forceinline FriendRequest_141115390(const FriendRequest_141115390& from) { SharedCtor(); ((Message_00000001412416D0*)this)->MergeFrom((const Message_00000001412416D0&)from); }
    __forceinline void SharedCtor() { _cached_size_ = 0; f_18 = 0; memset(_has_bits_, 0, sizeof(_has_bits_)); }
    virtual ~FriendRequest_141115390() {}   // 0x00000001412414B0
    FriendRequest_141115390* New() const;   // 0x0000000141241520
    void Clear();   // 0x000000014071A780
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014071A7F0
    int ByteSize() const;   // 0x000000014071A990
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x000000014071A8D0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x000000014071A940
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x0000000141241590
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x0000000141241830

    void set_18(unsigned long long n)
    {
        _has_bits_[0] |= 1;
        f_18 = n;
    }
};

struct Owner_141115390;
struct State_141115390;

// Looks the entry up while the state is locked and says whether the request can go out now.
struct Check_141115390
{
    Owner_141115390* pOwner;                    // +0x00
    unsigned long long* pId;                    // +0x08
    bool* pReady;                               // +0x10
};
struct CheckImpl_141115390 : FunctionImplBase, Check_141115390
{
	CheckImpl_141115390(Check_141115390 tCallable) : Check_141115390(tCallable) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
	void Invoke(void* pArgument) override;   // 0x000000014111C350
	void GetTypeInfo() override;   // 0x00000001400DD500
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C320
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C320
	void* GetCallable() override;   // 0x000000014005F300
};

__forceinline Payload_1413832F0::Payload_1413832F0(CheckImpl_141115390*, Check_141115390 tCallable) : nValue(1)
{
    ::new (this) CheckImpl_141115390(tCallable);
}

struct __declspec(align(8)) Pending_141115390
{
    unsigned long long nId;                     // +0x00
    KeptCallback_141115390 tCallback;           // +0x08

    Pending_141115390(unsigned long long n, const Payload_1413832F0& f) : nId(n), tCallback(f) {}
    Pending_141115390(Pending_141115390&& o) : nId(o.nId), tCallback(static_cast<KeptCallback_141115390&&>(o.tCallback)) {}
};
struct PendingImpl_141115390 : FunctionImplBase, Pending_141115390
{
	PendingImpl_141115390(Pending_141115390&& tCallable) : Pending_141115390(static_cast<Pending_141115390&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000140C81080
	void Invoke(void* pArgument) override;   // 0x000000014111C2D0
	void GetTypeInfo() override;   // 0x00000001404D55E0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C230
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C280
	void* GetCallable() override;   // 0x000000014005F300
};

// The request as the capture holds it on the stack: the same layout and vtable, no array member.
struct Kept_141115390
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    unsigned long long f_18;                    // 0x18

    __forceinline Kept_141115390(const FriendRequest_141115390& from) : pVtbl(*(void** const*)&from), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = 0;
        ((Message_00000001412416D0*)this)->MergeFrom((const Message_00000001412416D0&)from);
    }
};

struct __declspec(align(8)) Call_141115390
{
    Kept_141115390 tRequest;                    // +0x00
    KeptCallback_141115390 tCallback;           // +0x20
    Owner_141115390* pOwner;                    // +0x48

    Call_141115390(const FriendRequest_141115390& m, Payload_1413832F0&& f, Owner_141115390* p) : tRequest(m), tCallback(static_cast<Payload_1413832F0&&>(f)), pOwner(p) {}
    ~Call_141115390();   // 0x0000000141115760
};
struct HeldCall_141115390
{
    FriendRequest_141115390 tRequest;          // +0x00
    KeptCallback_141115390 tCallback;           // +0x20
    Owner_141115390* pOwner;                    // +0x48

    HeldCall_141115390(Call_141115390&& o) : tRequest((const FriendRequest_141115390&)o.tRequest), tCallback(static_cast<KeptCallback_141115390&&>(o.tCallback)), pOwner(o.pOwner) {}
};
struct CallImpl_141115390 : FunctionImplBase, HeldCall_141115390
{
	CallImpl_141115390(Call_141115390&& tCallable) : HeldCall_141115390(static_cast<Call_141115390&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014111E190
	void Invoke(void* pArgument) override;   // 0x000000014111BD10
	void GetTypeInfo() override;   // 0x0000000140C10600
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014111C1A0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014111C1B0
	void* GetCallable() override;   // 0x000000014005F300
};

struct Lock_141115390
{
    _RTL_SRWLOCK* pLock;

    __forceinline Lock_141115390(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    __forceinline ~Lock_141115390() { ReleaseSRWLockExclusive(pLock); }
};

struct Array_C2D740;
void sub_0000000140C2D740(Array_C2D740* pArray, unsigned long long nCapacity);   // 0x0000000140C2D740

struct Jobs_141115390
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

struct Service_141115390
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_141115390
{
    char aUnknown00[0x148];
    Service_141115390* pService;                // 0x148
};
struct Client_141115390
{
    char aUnknown00[0xB8];
    Services_141115390* pServices;              // 0xB8
    char tContext[8];                           // 0xC0
};
struct String_14124AA50;
struct IMessage_14124AA50;
void sub_000000014124AA50(unsigned int nConnection, const String_14124AA50& sTarget, const IMessage_14124AA50* pRequest, const Payload_1413832F0& tCallback);   // 0x000000014124AA50

struct Owner_141115390
{
    void* pUnknown00;                           // 0x000
    Client_141115390* pClient;                  // 0x008
    char aUnknown10[0x380];                     // 0x010
    State_141115390* pState;                    // 0x390
    _RTL_SRWLOCK tStateLock;                    // 0x398
    char aUnknown3A0[0x18];                     // 0x3A0
    _RTL_SRWLOCK tJobLock;                      // 0x3B8
    Jobs_141115390 tJobs;                       // 0x3C0

    __forceinline void WithState(const Payload_1413832F0& tVisitor)
    {
        Lock_141115390 tLock(&tStateLock);
        const_cast<Payload_1413832F0&>(tVisitor).Get()->Invoke(pState);
    }
    __forceinline void AddJob(const Payload_1413832F0& tJob)
    {
        Lock_141115390 tLock(&tJobLock);
        tJobs.PushBack(tJob);
    }
    void sub_0000000141115390(unsigned long long nId, Payload_1413832F0 tCallback);
};

// Sends a friends request for nId, or queues it when the state is not ready for it yet.
// 0x0000000141115390
void Owner_141115390::sub_0000000141115390(unsigned long long nId, Payload_1413832F0 tCallback)
{
    bool bReady = true;
    __declspec(align(16)) Check_141115390 tCheck = {this, &nId, &bReady};
    WithState(Payload_1413832F0((CheckImpl_141115390*)nullptr, tCheck));
    if (!bReady)
    {
        Payload_1413832F0 tJob((PendingImpl_141115390*)nullptr, Pending_141115390(nId, tCallback));
        AddJob(tJob);
        return;
    }
    FriendRequest_141115390 tRequest;
    tRequest.set_18(nId);
    {
        Payload_1413832F0 tJob((CallImpl_141115390*)nullptr, Call_141115390(tRequest, static_cast<Payload_1413832F0&&>(tCallback), this));
        sub_000000014124AA50(pClient->pServices->pService->nId, *(const String_14124AA50*)pClient->tContext, (const IMessage_14124AA50*)&tRequest, *(const Payload_1413832F0*)(&tJob));
    }
}
