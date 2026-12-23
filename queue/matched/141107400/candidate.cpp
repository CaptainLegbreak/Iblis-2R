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

struct Metadata_141107400
{
    void* pData;

    Metadata_141107400() : pData(nullptr) {}
    ~Metadata_141107400() { sub_0000000140A7CCF0(this); }
};

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern void* g_00000001417D9730[];   // 0x00000001417D9730

struct IMessage_141107400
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
    Metadata_141107400 internal_metadata;       // 0x08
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
        ((IMessage_141107400*)this)->Clear();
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
        ((IMessage_141107400*)this)->Clear();
        MergeFrom(from);
    }
};

extern const char g_00000001417CE928[];   // 0x00000001417CE928
struct Third_141107400
{
    const void* pVtbl;                          // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Message_00000001411765B0* f_18;             // 0x18
    void* f_20;                                 // 0x20
    unsigned long long f_28;                    // 0x28
    int f_30;                                   // 0x30

    __forceinline Third_141107400() : pVtbl(g_00000001417CE928), internal_metadata(nullptr), f_20(nullptr), f_28(0), f_30(0)
    {
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        f_18 = nullptr;
    }
    Message_00000001411765B0* mutable_18();   // 0x0000000140C60AA0
};

struct Message_00000001411E8FB0
{
    void** pVtbl;                               // 0x00
    Metadata_141107400 internal_metadata;       // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Message_00000001411765B0* f_18;             // 0x18
    Message_000000014119D330* f_20;             // 0x20
    Third_141107400* f_28;             // 0x28

    __forceinline Message_00000001411E8FB0() : pVtbl((void**)((const char*)g_00000001417D9730))
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = nullptr;
        memset(has_bits, 0, sizeof(has_bits));
    }
    void MergeFrom(const Message_00000001411E8FB0& from);   // 0x00000001411E8FB0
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
    Third_141107400* mutable_28()
    {
        has_bits[0] |= 4;
        if (f_28 == nullptr)
            f_28 = new Third_141107400;
        return f_28;
    }
};
struct Message_1411E8820
{
    static Message_1411E8820* default_instance_;   // 0x0000000141E0FD88
};

// The request as the call builds it; its destructor is inlined.
struct Request_141107400 : Message_00000001411E8FB0
{
    __forceinline ~Request_141107400()
    {
        pVtbl = (void**)((const char*)g_00000001417D9730);
        if ((void*)this != Message_1411E8820::default_instance_)
        {
            if (f_18)
                ((IMessage_141107400*)f_18)->DeletingDestructor(1);
            if (f_20)
                ((IMessage_141107400*)f_20)->DeletingDestructor(1);
            if (f_28)
                ((IMessage_141107400*)f_28)->DeletingDestructor(1);
        }
    }
};

// The copy the callback keeps.
struct Kept_141107400
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    void* f_28;                                 // 0x28

    Kept_141107400(const Message_00000001411E8FB0& from) : pVtbl((void**)((const char*)g_00000001417D9730)), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = nullptr;
        ((Message_00000001411E8FB0*)this)->MergeFrom(from);
    }
    Kept_141107400(const Kept_141107400& from) : Kept_141107400((const Message_00000001411E8FB0&)from) {}
    ~Kept_141107400();   // 0x00000001411E8820
};

struct Lock_141107400
{
    _RTL_CRITICAL_SECTION* pSection;

    __forceinline Lock_141107400(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_141107400() { LeaveCriticalSection(pSection); }
};

struct Service_141107400
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_141107400
{
    char aUnknown00[0x148];
    Service_141107400* pService;                // 0x148
};
struct Client_141107400
{
    char aUnknown00[0xB8];
    Services_141107400* pServices;              // 0xB8
};

struct Owner_141107400;

// The callback as the call keeps it.
struct KeptCallback_141107400
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141107400(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_141107400(KeptCallback_141107400&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_141107400() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

struct __declspec(align(8)) Callable_141107400
{
    Owner_141107400* pOwner;                    // +0x00
    Kept_141107400 tRequest;                    // +0x08
    KeptCallback_141107400 tCallback;                 // +0x30

    Callable_141107400(Owner_141107400* p, const Message_00000001411E8FB0& m, Function_14008F8C0&& f) : pOwner(p), tRequest(m), tCallback(static_cast<Function_14008F8C0&&>(f)) {}
    Callable_141107400(Callable_141107400&& o) : pOwner(o.pOwner), tRequest(o.tRequest), tCallback(static_cast<KeptCallback_141107400&&>(o.tCallback)) {}
};

struct FunctionImpl_141107400 : FunctionImplBase, Callable_141107400
{
	FunctionImpl_141107400(Callable_141107400&& tCallable) : Callable_141107400(static_cast<Callable_141107400&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141110280
	void Invoke(const int& nError) override;   // 0x000000014110D090
	void GetTypeInfo() override;   // 0x0000000140D12680
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014110DC80
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110DC90
	void* GetCallable() override;   // 0x000000014005F300
};

extern const int g_00000001416D2B74;   // 0x00000001416D2B74
struct IMessage_141232DC0;
struct Payload_1413832F0;
void sub_0000000141232DC0(unsigned int nService, const IMessage_141232DC0* pRequest, const Payload_1413832F0& tCallback);   // 0x0000000141232DC0

struct Owner_141107400
{
    void* pUnknown00;                               // 0x00
    Client_141107400* pClient;                      // 0x08
    char aUnknown10[0x30];                          // 0x10
    Message_00000001411765B0 tAccount;              // 0x40
    char tSection[0x28];                            // 0x60

    __forceinline bool HasAccount()
    {
        Lock_141107400 tLock((_RTL_CRITICAL_SECTION*)tSection);
        return !tAccount.Equals(Message_00000001411765B0());
    }
    void sub_0000000141107400(const Message_00000001411765B0& tTarget, const Message_000000014119D330& tValue, Function_14008F8C0&& tCallback);
};

// Sends a channel request for the logged-in account; without one the callback gets the error at once.
// 0x0000000141107400
void Owner_141107400::sub_0000000141107400(const Message_00000001411765B0& tTarget, const Message_000000014119D330& tValue, Function_14008F8C0&& tCallback)
{
    if (!HasAccount())
    {
        tCallback.Get()->Invoke(g_00000001416D2B74);
        return;
    }
    Request_141107400 tRequest;
    tRequest.mutable_18()->CopyFrom(tTarget);
    tRequest.mutable_20()->CopyFrom(tValue);
    tRequest.mutable_28()->mutable_18()->CopyFrom(tTarget);
    Owner_141107400* const& pSelf = this;
    {
        Function_14008F8C0 tJob((FunctionImpl_141107400*)nullptr, Callable_141107400(pSelf, tRequest, static_cast<Function_14008F8C0&&>(tCallback)));
        sub_0000000141232DC0(pSelf->pClient->pServices->pService->nId, (const IMessage_141232DC0*)&tRequest, (const Payload_1413832F0&)tJob);
    }
}
