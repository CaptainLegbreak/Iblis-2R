#include "D2R/Allocator.h"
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
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
	virtual void Invoke(const int& nError) = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14008F8C0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(Function_14008F8C0&& tOther)
    {
        sub_000000014006B8F0(&nValue, &tOther.nValue);
    }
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


struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

void* operator new(size_t nSize)
{
    return GetAllocator()->Allocate(nSize, 16);
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_1411084C0
{
    void* pData;

    Metadata_1411084C0() : pData(nullptr) {}
    ~Metadata_1411084C0() { sub_0000000140A7CCF0(this); }
};

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern void* g_00000001417DA508[];   // 0x00000001417DA508

struct IMessage_1411084C0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

// The game account a call is made for.
struct Message_00000001411765B0
{
    void** pVtbl;                               // 0x00
    Metadata_1411084C0 internal_metadata;       // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    int f_18;                                   // 0x18
    int f_1c;                                   // 0x1C
    int f_20;                                   // 0x20


    __forceinline Message_00000001411765B0() : pVtbl(g_00000001417CBF80)
    {
        nCachedSize = 0; f_1c = 0; f_18 = 0; f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_00000001411765B0() { pVtbl = g_00000001417CBF80; }
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
    void CopyFrom(const Message_00000001411765B0& from)
    {
        if (&from == this)
            return;
        ((IMessage_1411084C0*)this)->Clear();
        MergeFrom(from);
    }
    __forceinline bool Equals(const Message_00000001411765B0& other) const
    {
        return f_18 == other.f_18 && f_1c == other.f_1c && f_20 == other.f_20;
    }
};

struct Message_000000014119D330
{
    void** pVtable;                              // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Message_000000014119D330() : internal_metadata(nullptr), pVtable((void**)((const char*)g_00000001417CE390))
    {
        has_bits[0] = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
    }
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
    void CopyFrom(const Message_000000014119D330& from)
    {
        if (&from == this)
            return;
        ((IMessage_1411084C0*)this)->Clear();
        MergeFrom(from);
    }
};

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417CEE00[];   // 0x00000001417CEE00
struct Third_1411084C0
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    ProtoString_1413B9650* f_18;                // 0x18
    void* f_20;                                 // 0x20
    int f_28;                                   // 0x28
    int f_2c;                                   // 0x2C
    int f_30;                                   // 0x30

    __forceinline Third_1411084C0() : pVtbl((void**)g_00000001417CEE00), internal_metadata(nullptr), f_20(nullptr), f_28(0), f_2c(0), f_30(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        f_18 = pEmpty;
    }
    void CopyFrom(const Third_1411084C0& from);   // 0x00000001404E5600
};

struct Message_00000001411E7C50
{
    void** pVtbl;                               // 0x00
    Metadata_1411084C0 internal_metadata;       // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Message_00000001411765B0* f_18;             // 0x18
    Message_000000014119D330* f_20;             // 0x20
    Third_1411084C0* f_28;           // 0x28

    __forceinline Message_00000001411E7C50() : pVtbl((void**)((const char*)g_00000001417DA508))
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = nullptr;
        memset(has_bits, 0, sizeof(has_bits));
    }
    void MergeFrom(const Message_00000001411E7C50& from);   // 0x00000001411E7C50
    Message_00000001411765B0* mutable_18()
    {
        has_bits[0] |= 1;
        if (f_18 == nullptr)
            f_18 = new Message_00000001411765B0;
        return f_18;
    }
    Message_000000014119D330* mutable_20()
    {
        has_bits[0] |= 2;
        if (f_20 == nullptr)
            f_20 = new Message_000000014119D330;
        return f_20;
    }
    Third_1411084C0* mutable_28()
    {
        has_bits[0] |= 4;
        if (f_28 == nullptr)
            f_28 = new Third_1411084C0;
        return f_28;
    }
};
struct Message_1411E71B0
{
    static Message_1411E71B0* default_instance_;   // 0x0000000141E0FD10
};

// The request as the call builds it; its destructor is inlined.
struct Request_1411084C0 : Message_00000001411E7C50
{
    __forceinline ~Request_1411084C0()
    {
        pVtbl = (void**)((const char*)g_00000001417DA508);
        if ((void*)this != Message_1411E71B0::default_instance_)
        {
            if (f_18)
                ((IMessage_1411084C0*)f_18)->DeletingDestructor(1);
            if (f_20)
                ((IMessage_1411084C0*)f_20)->DeletingDestructor(1);
            if (f_28)
                ((IMessage_1411084C0*)f_28)->DeletingDestructor(1);
        }
    }
};

// The copy the callback keeps.
struct Kept_1411084C0
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    unsigned long long f_28;                    // 0x28

    Kept_1411084C0(const Message_00000001411E7C50& from) : pVtbl((void**)((const char*)g_00000001417DA508)), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = 0;
        ((Message_00000001411E7C50*)this)->MergeFrom(from);
    }
    Kept_1411084C0(const Kept_1411084C0& from) : Kept_1411084C0((const Message_00000001411E7C50&)from) {}
    ~Kept_1411084C0();   // 0x00000001411E71B0
};

struct Lock_1411084C0
{
    _RTL_CRITICAL_SECTION* pSection;

    __forceinline Lock_1411084C0(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_1411084C0() { LeaveCriticalSection(pSection); }
};

struct Service_1411084C0
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_1411084C0
{
    char aUnknown00[0x148];
    Service_1411084C0* pService;                // 0x148
};
struct Client_1411084C0
{
    char aUnknown00[0xB8];
    Services_1411084C0* pServices;              // 0xB8
};

struct Owner_1411084C0;

// The callback as the call keeps it.
struct KeptCallback_1411084C0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1411084C0(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_1411084C0(KeptCallback_1411084C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_1411084C0() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

struct __declspec(align(8)) Callable_1411084C0
{
    Owner_1411084C0* pOwner;                    // +0x00
    Kept_1411084C0 tRequest;                    // +0x08
    KeptCallback_1411084C0 tCallback;                 // +0x38

    Callable_1411084C0(Owner_1411084C0* p, const Message_00000001411E7C50& m, Function_14008F8C0&& f) : pOwner(p), tRequest(m), tCallback(static_cast<Function_14008F8C0&&>(f)) {}
    Callable_1411084C0(Callable_1411084C0&& o) : pOwner(o.pOwner), tRequest(o.tRequest), tCallback(static_cast<KeptCallback_1411084C0&&>(o.tCallback)) {}
};

struct FunctionImpl_1411084C0 : FunctionImplBase, Callable_1411084C0
{
	FunctionImpl_1411084C0(Callable_1411084C0&& tCallable) : Callable_1411084C0(static_cast<Callable_1411084C0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x00000001411104F0
	void Invoke(const int& nError) override;   // 0x000000014110D090
	void GetTypeInfo() override;   // 0x0000000140D12680
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014110D850
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110D860
	void* GetCallable() override;   // 0x000000014005F300
};

extern const int g_00000001416D2B74;   // 0x00000001416D2B74
struct IMessage_141232AA0;
struct Payload_1413832F0;
void sub_0000000141232AA0(unsigned int, IMessage_141232AA0 const*, Payload_1413832F0 const&);   // 0x0000000141232AA0

struct Owner_1411084C0
{
    void* pUnknown00;                               // 0x00
    Client_1411084C0* pClient;                      // 0x08
    char aUnknown10[0x30];                          // 0x10
    Message_00000001411765B0 tAccount;              // 0x40
    char tSection[0x28];                            // 0x68

    __forceinline bool HasAccount()
    {
        Lock_1411084C0 tLock((_RTL_CRITICAL_SECTION*)tSection);
        return !tAccount.Equals(Message_00000001411765B0());
    }
    void sub_00000001411084C0(const Message_00000001411765B0& tTarget, const Message_000000014119D330& tValue, const Third_1411084C0& tThird, Function_14008F8C0&& tCallback);
};

// Sends a channel request for the logged-in account; without one the callback gets the error at once.
// 0x00000001411084C0
void Owner_1411084C0::sub_00000001411084C0(const Message_00000001411765B0& tTarget, const Message_000000014119D330& tValue, const Third_1411084C0& tThird, Function_14008F8C0&& tCallback)
{
    if (!HasAccount())
    {
        tCallback.Get()->Invoke(g_00000001416D2B74);
        return;
    }
    Request_1411084C0 tRequest;
    tRequest.mutable_18()->CopyFrom(tTarget);
    tRequest.mutable_20()->CopyFrom(tValue);
    tRequest.mutable_28()->CopyFrom(tThird);
    {
        Function_14008F8C0 tJob((FunctionImpl_1411084C0*)nullptr, Callable_1411084C0(this, tRequest, static_cast<Function_14008F8C0&&>(tCallback)));
        sub_0000000141232AA0(pClient->pServices->pService->nId, reinterpret_cast<const IMessage_141232AA0*>(&tRequest), reinterpret_cast<const Payload_1413832F0&>(tJob));
    }
}
