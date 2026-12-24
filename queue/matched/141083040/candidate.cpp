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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke(const int& nError) = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007FF80(Function_14007FF80&& tOther)
    {
        sub_00000001400660D0(&nValue, &tOther.nValue);
    }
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


struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

void* operator new(size_t nSize)
{
    return GetAllocator()->Allocate(nSize, 16);
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Metadata_141083040
{
    void* pData;

    Metadata_141083040() : pData(nullptr) {}
    ~Metadata_141083040() { sub_0000000140A02FE0(this); }
};

extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern void* g_00000001416EC580[];   // 0x00000001416EC580

struct IMessage_141083040
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

// The game account a call is made for.
struct Message_00000001410F2100
{
    void** pVtbl;                               // 0x00
    Metadata_141083040 internal_metadata;       // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    int f_18;                                   // 0x18
    int f_1c;                                   // 0x1C
    int f_20;                                   // 0x20


    __forceinline Message_00000001410F2100() : pVtbl(g_00000001416DE220)
    {
        nCachedSize = 0; f_1c = 0; f_18 = 0; f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Message_00000001410F2100() { pVtbl = g_00000001416DE220; }
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
    void CopyFrom(const Message_00000001410F2100& from)
    {
        if (&from == this)
            return;
        ((IMessage_141083040*)this)->Clear();
        MergeFrom(from);
    }
    __forceinline bool Equals(const Message_00000001410F2100& other) const
    {
        return f_18 == other.f_18 && f_1c == other.f_1c && f_20 == other.f_20;
    }
};

struct Message_0000000141118C70
{
    void** pVtable;                              // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    int f_20;                                   // 0x20
    int f_24;                                   // 0x24

    __forceinline Message_0000000141118C70() : internal_metadata(nullptr), pVtable((void**)((const char*)g_00000001416E0F88))
    {
        has_bits[0] = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
    }
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
    void CopyFrom(const Message_0000000141118C70& from)
    {
        if (&from == this)
            return;
        ((IMessage_141083040*)this)->Clear();
        MergeFrom(from);
    }
};

extern const char g_00000001416E13C8[];   // 0x00000001416E13C8
struct Third_141083040
{
    const void* pVtbl;                          // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Message_00000001410F2100* f_18;             // 0x18
    void* f_20;                                 // 0x20
    unsigned long long f_28;                    // 0x28
    int f_30;                                   // 0x30

    __forceinline Third_141083040() : pVtbl(g_00000001416E13C8), internal_metadata(nullptr), f_20(nullptr), f_28(0), f_30(0)
    {
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        f_18 = nullptr;
    }
    Message_00000001410F2100* mutable_18();   // 0x0000000140BE5690
};

struct Message_0000000141164770
{
    void** pVtbl;                               // 0x00
    Metadata_141083040 internal_metadata;       // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Message_00000001410F2100* f_18;             // 0x18
    Message_0000000141118C70* f_20;             // 0x20
    Third_141083040* f_28;             // 0x28

    __forceinline Message_0000000141164770() : pVtbl((void**)((const char*)g_00000001416EC580))
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = nullptr;
        memset(has_bits, 0, sizeof(has_bits));
    }
    void MergeFrom(const Message_0000000141164770& from);   // 0x0000000141164770
    Message_00000001410F2100* mutable_18()
    {
        has_bits[0] |= 1;
        if (f_18 == nullptr)
            f_18 = new Message_00000001410F2100;
        return f_18;
    }
    Message_0000000141118C70* mutable_20()
    {
        has_bits[0] |= 2;
        if (f_20 == nullptr)
            f_20 = new Message_0000000141118C70;
        return f_20;
    }
    Third_141083040* mutable_28()
    {
        has_bits[0] |= 4;
        if (f_28 == nullptr)
            f_28 = new Third_141083040;
        return f_28;
    }
};
struct Message_141163FE0
{
    static Message_141163FE0* default_instance_;   // 0x0000000141D20B30
};

// The request as the call builds it; its destructor is inlined.
struct Request_141083040 : Message_0000000141164770
{
    __forceinline ~Request_141083040()
    {
        pVtbl = (void**)((const char*)g_00000001416EC580);
        if ((void*)this != Message_141163FE0::default_instance_)
        {
            if (f_18)
                ((IMessage_141083040*)f_18)->DeletingDestructor(1);
            if (f_20)
                ((IMessage_141083040*)f_20)->DeletingDestructor(1);
            if (f_28)
                ((IMessage_141083040*)f_28)->DeletingDestructor(1);
        }
    }
};

// The copy the callback keeps.
struct Kept_141083040
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    void* f_28;                                 // 0x28

    Kept_141083040(const Message_0000000141164770& from) : pVtbl((void**)((const char*)g_00000001416EC580)), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = nullptr;
        ((Message_0000000141164770*)this)->MergeFrom(from);
    }
    Kept_141083040(const Kept_141083040& from) : Kept_141083040((const Message_0000000141164770&)from) {}
    ~Kept_141083040();   // 0x0000000141163FE0
};

struct Lock_141083040
{
    _RTL_CRITICAL_SECTION* pSection;

    __forceinline Lock_141083040(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_141083040() { LeaveCriticalSection(pSection); }
};

struct Service_141083040
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_141083040
{
    char aUnknown00[0x148];
    Service_141083040* pService;                // 0x148
};
struct Client_141083040
{
    char aUnknown00[0xB8];
    Services_141083040* pServices;              // 0xB8
};

struct Owner_141083040;

// The callback as the call keeps it.
struct KeptCallback_141083040
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141083040(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_141083040(KeptCallback_141083040&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_141083040() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

struct __declspec(align(8)) Callable_141083040
{
    Owner_141083040* pOwner;                    // +0x00
    Kept_141083040 tRequest;                    // +0x08
    KeptCallback_141083040 tCallback;                 // +0x30

    Callable_141083040(Owner_141083040* p, const Message_0000000141164770& m, Function_14007FF80&& f) : pOwner(p), tRequest(m), tCallback(static_cast<Function_14007FF80&&>(f)) {}
    Callable_141083040(Callable_141083040&& o) : pOwner(o.pOwner), tRequest(o.tRequest), tCallback(static_cast<KeptCallback_141083040&&>(o.tCallback)) {}
};

struct FunctionImpl_141083040 : FunctionImplBase, Callable_141083040
{
	FunctionImpl_141083040(Callable_141083040&& tCallable) : Callable_141083040(static_cast<Callable_141083040&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014108BEA0
	void Invoke(const int& nError) override;   // 0x0000000141088CD0
	void GetTypeInfo() override;   // 0x0000000140C8FC20
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410898C0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410898D0
	void* GetCallable() override;   // 0x000000014005F0E0
};

extern const int g_00000001415EAC5C;   // 0x00000001415EAC5C
struct IMessage_1411AE550;
struct Payload_1412F4B00;
void sub_00000001411AE550(unsigned int nService, const IMessage_1411AE550* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411AE550

struct Owner_141083040
{
    void* pUnknown00;                               // 0x00
    Client_141083040* pClient;                      // 0x08
    char aUnknown10[0x30];                          // 0x10
    Message_00000001410F2100 tAccount;              // 0x40
    char tSection[0x28];                            // 0x60

    __forceinline bool HasAccount()
    {
        Lock_141083040 tLock((_RTL_CRITICAL_SECTION*)tSection);
        return !tAccount.Equals(Message_00000001410F2100());
    }
    void sub_0000000141083040(const Message_00000001410F2100& tTarget, const Message_0000000141118C70& tValue, Function_14007FF80&& tCallback);
};

// Sends a channel request for the logged-in account; without one the callback gets the error at once.
// 0x0000000141083040
void Owner_141083040::sub_0000000141083040(const Message_00000001410F2100& tTarget, const Message_0000000141118C70& tValue, Function_14007FF80&& tCallback)
{
    if (!HasAccount())
    {
        tCallback.Get()->Invoke(g_00000001415EAC5C);
        return;
    }
    Request_141083040 tRequest;
    tRequest.mutable_18()->CopyFrom(tTarget);
    tRequest.mutable_20()->CopyFrom(tValue);
    tRequest.mutable_28()->mutable_18()->CopyFrom(tTarget);
    Owner_141083040* const& pSelf = this;
    {
        Function_14007FF80 tJob((FunctionImpl_141083040*)nullptr, Callable_141083040(pSelf, tRequest, static_cast<Function_14007FF80&&>(tCallback)));
        sub_00000001411AE550(pSelf->pClient->pServices->pService->nId, (const IMessage_1411AE550*)&tRequest, (const Payload_1412F4B00&)tJob);
    }
}
