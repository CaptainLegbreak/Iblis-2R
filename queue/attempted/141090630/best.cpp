#include <new>
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
inline void* AllocPayload_14007FF80(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    // the slot is read before the arguments, as the original does
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))(*(void***)pAllocator)[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke(void* pArgument) = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Check_141090630;
struct CheckImpl_141090630;
struct Function_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007FF80(Function_14007FF80&& tOther) : nValue(1)
    {
        sub_000000014007FF80(&nValue, &tOther.nValue);
    }
    Function_14007FF80(const Function_14007FF80& tOther) : nValue(1)
    {
        sub_000000014006E5A0((Storage_14006E5A0*)&nValue, (Storage_14006E5A0*)&tOther.nValue);
    }
    Function_14007FF80(CheckImpl_141090630*, Check_141090630 tCallable);
    template <class Impl, class Callable>
    Function_14007FF80(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007FF80(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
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

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
// The callback as a call keeps it.
struct KeptCallback_141090630
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141090630(Function_14007FF80&& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    KeptCallback_141090630(const Function_14007FF80& tOther) : nValue(1) { sub_000000014006E5A0((Storage_14006E5A0*)&nValue, (Storage_14006E5A0*)&tOther.nValue); }
    KeptCallback_141090630(KeptCallback_141090630&& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_141090630() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// The unknown fields start empty.
struct UnknownFields_141090630 : ::google::protobuf::UnknownFieldSet
{
    __forceinline UnknownFields_141090630() { *(void**)this = nullptr; }
};

// The typed MergeFrom, under the name its own unit gives the message.
struct Message_00000001411BD840
{
    void MergeFrom(const Message_00000001411BD840& from);   // 0x00000001411BD840
};

class FriendRequest_141090630;
// Internal linkage: the pointer is this unit's own.
static FriendRequest_141090630* default_instance_;   // 0x0000000141D20E50

class FriendRequest_141090630 : public ::google::protobuf::Message
{
public:
    UnknownFields_141090630 _unknown_fields_;
    unsigned _has_bits_[1];
    mutable int _cached_size_;
    unsigned long long f_18;
    ::google::protobuf::Message* f_20;

    __forceinline FriendRequest_141090630() { SharedCtor(); }
    __forceinline FriendRequest_141090630(const FriendRequest_141090630& from) { SharedCtor(); ((Message_00000001411BD840*)this)->MergeFrom((const Message_00000001411BD840&)from); }
    __forceinline void SharedCtor() { _cached_size_ = 0; f_18 = 0; f_20 = nullptr; memset(_has_bits_, 0, sizeof(_has_bits_)); }
    virtual ~FriendRequest_141090630() { if (this != default_instance_) delete f_20; }   // 0x00000001411BD110   // 0x00000001411BD110
    FriendRequest_141090630* New() const;   // 0x00000001411BD1A0
    void Clear();   // 0x00000001411BD210
    bool IsInitialized() const;   // 0x00000001400979B0
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001411BD2E0
    int ByteSize() const;   // 0x00000001411BD5D0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x00000001411BD410
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x00000001411BD500
    int GetCachedSize() const;   // 0x00000001406A2180
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x00000001406A3350
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x00000001411BD700
    void SetCachedSize(int size) const;   // 0x00000001406A2A60
    ::google::protobuf::Metadata GetMetadata() const;   // 0x00000001411BD9D0

    void set_18(unsigned long long n)
    {
        _has_bits_[0] |= 1;
        f_18 = n;
    }
};

struct Owner_141090630;
struct State_141090630;

// Looks the entry up while the state is locked and says whether the request can go out now.
struct Check_141090630
{
    Owner_141090630* pOwner;                    // +0x00
    unsigned long long* pId;                    // +0x08
    bool* pReady;                               // +0x10
};
struct CheckImpl_141090630 : FunctionImplBase, Check_141090630
{
	CheckImpl_141090630(Check_141090630 tCallable) : Check_141090630(tCallable) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
	void Invoke(void* pArgument) override;   // 0x0000000141097DE0
	void GetTypeInfo() override;   // 0x00000001400C5CF0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141097DB0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141097DB0
	void* GetCallable() override;   // 0x000000014005F0E0
};

__forceinline Function_14007FF80::Function_14007FF80(CheckImpl_141090630*, Check_141090630 tCallable) : nValue(1)
{
    ::new (this) CheckImpl_141090630(tCallable);
}

struct __declspec(align(8)) Pending_141090630
{
    unsigned long long nId;                     // +0x00
    KeptCallback_141090630 tCallback;           // +0x08

    Pending_141090630(unsigned long long n, const Function_14007FF80& f) : nId(n), tCallback(f) {}
    Pending_141090630(Pending_141090630&& o) : nId(o.nId), tCallback(static_cast<KeptCallback_141090630&&>(o.tCallback)) {}
};
struct PendingImpl_141090630 : FunctionImplBase, Pending_141090630
{
	PendingImpl_141090630(Pending_141090630&& tCallable) : Pending_141090630(static_cast<Pending_141090630&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000140C05750
	void Invoke(void* pArgument) override;   // 0x0000000141097BE0
	void GetTypeInfo() override;   // 0x0000000140488EC0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141097B40
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141097B90
	void* GetCallable() override;   // 0x000000014005F0E0
};

// The request as the capture holds it on the stack: the same layout and vtable, no array member.
struct Kept_141090630
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    unsigned long long f_18;                    // 0x18
    void* f_20;                                 // 0x20

    __forceinline Kept_141090630(const FriendRequest_141090630& from) : pVtbl(*(void** const*)&from), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = 0;
        f_20 = nullptr;
        ((Message_00000001411BD840*)this)->MergeFrom((const Message_00000001411BD840&)from);
    }
};

struct __declspec(align(8)) Call_141090630
{
    Kept_141090630 tRequest;                    // +0x00
    KeptCallback_141090630 tCallback;           // +0x28
    Owner_141090630* pOwner;                    // +0x50

    Call_141090630(const FriendRequest_141090630& m, Function_14007FF80&& f, Owner_141090630* p) : tRequest(m), tCallback(static_cast<Function_14007FF80&&>(f)), pOwner(p) {}
    ~Call_141090630();   // 0x0000000141090A00
};
struct HeldCall_141090630
{
    FriendRequest_141090630 tRequest;          // +0x00
    KeptCallback_141090630 tCallback;           // +0x28
    Owner_141090630* pOwner;                    // +0x50

    HeldCall_141090630(Call_141090630&& o) : tRequest((const FriendRequest_141090630&)o.tRequest), tCallback(static_cast<KeptCallback_141090630&&>(o.tCallback)), pOwner(o.pOwner) {}
};
struct CallImpl_141090630 : FunctionImplBase, HeldCall_141090630
{
	CallImpl_141090630(Call_141090630&& tCallable) : HeldCall_141090630(static_cast<Call_141090630&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141099980
	void Invoke(void* pArgument) override;   // 0x0000000141097ED0
	void GetTypeInfo() override;   // 0x0000000140BF0430
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141097E30
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141097E40
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct Lock_141090630
{
    _RTL_SRWLOCK* pLock;

    __forceinline Lock_141090630(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    __forceinline ~Lock_141090630() { ReleaseSRWLockExclusive(pLock); }
};

struct Array_C2D740;
void sub_0000000140BB2850(Array_C2D740* pArray, unsigned long long nCapacity);   // 0x0000000140BB2850

struct Jobs_141090630
{
    Function_14007FF80* pData;                  // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(const Function_14007FF80& tJob)
    {
        if (nSize == nCapacity)
            sub_0000000140BB2850((Array_C2D740*)this, nCapacity + 1);
        ::new (pData + nSize) Function_14007FF80(tJob);
        ++nSize;
    }
};

struct Service_141090630
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_141090630
{
    char aUnknown00[0x148];
    Service_141090630* pService;                // 0x148
};
struct Client_141090630
{
    char aUnknown00[0xB8];
    Services_141090630* pServices;              // 0xB8
    char tContext[8];                           // 0xC0
};
struct String_141186170;
struct IMessage_1411C5D90;
struct Payload_1412F4B00;
void sub_00000001411C5D90(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411C5D90* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411C5D90

struct Owner_141090630
{
    void* pUnknown00;                           // 0x000
    Client_141090630* pClient;                  // 0x008
    char aUnknown10[0x380];                     // 0x010
    State_141090630* pState;                    // 0x390
    _RTL_SRWLOCK tStateLock;                    // 0x398
    char aUnknown3A0[0x18];                     // 0x3A0
    _RTL_SRWLOCK tJobLock;                      // 0x3B8
    Jobs_141090630 tJobs;                       // 0x3C0

    __forceinline void WithState(const Function_14007FF80& tVisitor)
    {
        Lock_141090630 tLock(&tStateLock);
        const_cast<Function_14007FF80&>(tVisitor).Get()->Invoke(pState);
    }
    __forceinline void AddJob(const Function_14007FF80& tJob)
    {
        Lock_141090630 tLock(&tJobLock);
        tJobs.PushBack(tJob);
    }
    void sub_0000000141090630(unsigned long long nId, Function_14007FF80 tCallback);
};

// Sends a friends request for nId, or queues it when the state is not ready for it yet.
// 0x0000000141090630
void Owner_141090630::sub_0000000141090630(unsigned long long nId, Function_14007FF80 tCallback)
{
    bool bReady = true;
    __declspec(align(16)) Check_141090630 tCheck = {this, &nId, &bReady};
    WithState(Function_14007FF80((CheckImpl_141090630*)nullptr, tCheck));
    if (!bReady)
    {
        Function_14007FF80 tJob((PendingImpl_141090630*)nullptr, Pending_141090630(nId, tCallback));
        AddJob(tJob);
        return;
    }
    FriendRequest_141090630 tRequest;
    tRequest.set_18(nId);
    {
        Function_14007FF80 tJob((CallImpl_141090630*)nullptr, Call_141090630(tRequest, static_cast<Function_14007FF80&&>(tCallback), this));
        sub_00000001411C5D90(pClient->pServices->pService->nId, reinterpret_cast<String_141186170 const&>(pClient->tContext), reinterpret_cast<IMessage_1411C5D90 const*>(&tRequest), reinterpret_cast<Payload_1412F4B00 const&>(tJob));
    }
}
