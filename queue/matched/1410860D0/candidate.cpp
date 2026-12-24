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

struct Metadata_1410860D0
{
    void* pData;

    Metadata_1410860D0() : pData(nullptr) {}
    ~Metadata_1410860D0() { sub_0000000140A02FE0(this); }
};

extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern void* g_00000001416EC010[];   // 0x00000001416EC010

struct IMessage_1410860D0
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
    Metadata_1410860D0 internal_metadata;       // 0x08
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
        ((IMessage_1410860D0*)this)->Clear();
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
        ((IMessage_1410860D0*)this)->Clear();
        MergeFrom(from);
    }
};

extern char g_00000001416E0E48[];   // 0x00000001416E0E48
struct Third_1410860D0
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    int f_28;                                   // 0x28
    int f_2c;                                   // 0x2C
    int nPad30;                                 // 0x30

    __forceinline Third_1410860D0() : internal_metadata(nullptr), pVtbl((void**)g_00000001416E0E48), f_20(nullptr), f_28(0), f_2c(0)
    {
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        f_18 = nullptr;
    }
    void MergeFrom(const Third_1410860D0& from);   // 0x0000000141119D50
    void CopyFrom(const Third_1410860D0& from)
    {
        if (&from == this)
            return;
        ((IMessage_1410860D0*)this)->Clear();
        MergeFrom(from);
    }
};

struct Message_0000000141166BB0
{
    void** pVtbl;                               // 0x00
    Metadata_1410860D0 internal_metadata;       // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Message_00000001410F2100* f_18;             // 0x18
    Message_0000000141118C70* f_20;             // 0x20
    Third_1410860D0* f_28;           // 0x28

    __forceinline Message_0000000141166BB0() : pVtbl((void**)((const char*)g_00000001416EC010))
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = nullptr;
        memset(has_bits, 0, sizeof(has_bits));
    }
    void MergeFrom(const Message_0000000141166BB0& from);   // 0x0000000141166BB0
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
    Third_1410860D0* mutable_28()
    {
        has_bits[0] |= 4;
        if (f_28 == nullptr)
            f_28 = new Third_1410860D0;
        return f_28;
    }
};
struct Message_141166420
{
    static Message_141166420* default_instance_;   // 0x0000000141D20B78
};

// The request as the call builds it; its destructor is inlined.
struct Request_1410860D0 : Message_0000000141166BB0
{
    __forceinline ~Request_1410860D0()
    {
        pVtbl = (void**)((const char*)g_00000001416EC010);
        if ((void*)this != Message_141166420::default_instance_)
        {
            if (f_18)
                ((IMessage_1410860D0*)f_18)->DeletingDestructor(1);
            if (f_20)
                ((IMessage_1410860D0*)f_20)->DeletingDestructor(1);
            if (f_28)
                ((IMessage_1410860D0*)f_28)->DeletingDestructor(1);
        }
    }
};

// The copy the callback keeps.
struct Kept_1410860D0
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    unsigned long long f_28;                    // 0x28

    Kept_1410860D0(const Message_0000000141166BB0& from) : pVtbl((void**)((const char*)g_00000001416EC010)), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = 0;
        ((Message_0000000141166BB0*)this)->MergeFrom(from);
    }
    Kept_1410860D0(const Kept_1410860D0& from) : Kept_1410860D0((const Message_0000000141166BB0&)from) {}
    ~Kept_1410860D0();   // 0x0000000141166420
};

struct Lock_1410860D0
{
    _RTL_CRITICAL_SECTION* pSection;

    __forceinline Lock_1410860D0(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_1410860D0() { LeaveCriticalSection(pSection); }
};

struct Service_1410860D0
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_1410860D0
{
    char aUnknown00[0x148];
    Service_1410860D0* pService;                // 0x148
};
struct Client_1410860D0
{
    char aUnknown00[0xB8];
    Services_1410860D0* pServices;              // 0xB8
};

struct Owner_1410860D0;

// The callback as the call keeps it.
struct KeptCallback_1410860D0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1410860D0(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_1410860D0(KeptCallback_1410860D0&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_1410860D0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

struct __declspec(align(8)) Callable_1410860D0
{
    Owner_1410860D0* pOwner;                    // +0x00
    Kept_1410860D0 tRequest;                    // +0x08
    KeptCallback_1410860D0 tCallback;                 // +0x38

    Callable_1410860D0(Owner_1410860D0* p, const Message_0000000141166BB0& m, Function_14007FF80&& f) : pOwner(p), tRequest(m), tCallback(static_cast<Function_14007FF80&&>(f)) {}
    Callable_1410860D0(Callable_1410860D0&& o) : pOwner(o.pOwner), tRequest(o.tRequest), tCallback(static_cast<KeptCallback_1410860D0&&>(o.tCallback)) {}
};

struct FunctionImpl_1410860D0 : FunctionImplBase, Callable_1410860D0
{
	FunctionImpl_1410860D0(Callable_1410860D0&& tCallable) : Callable_1410860D0(static_cast<Callable_1410860D0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014108C5A0
	void Invoke(const int& nError) override;   // 0x0000000141088CD0
	void GetTypeInfo() override;   // 0x0000000140C8FC20
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141088C40
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141088C50
	void* GetCallable() override;   // 0x000000014005F0E0
};

extern const int g_00000001415EAC5C;   // 0x00000001415EAC5C
struct IMessage_1411AEEB0;
struct Payload_1412F4B00;
void sub_00000001411AEEB0(unsigned int, IMessage_1411AEEB0 const*, Payload_1412F4B00 const&);   // 0x00000001411AEEB0

struct Owner_1410860D0
{
    void* pUnknown00;                               // 0x00
    Client_1410860D0* pClient;                      // 0x08
    char aUnknown10[0x30];                          // 0x10
    Message_00000001410F2100 tAccount;              // 0x40
    char tSection[0x28];                            // 0x68

    __forceinline bool HasAccount()
    {
        Lock_1410860D0 tLock((_RTL_CRITICAL_SECTION*)tSection);
        return !tAccount.Equals(Message_00000001410F2100());
    }
    void sub_00000001410860D0(const Message_00000001410F2100& tTarget, const Message_0000000141118C70& tValue, const Third_1410860D0& tThird, Function_14007FF80&& tCallback);
};

// Sends a channel request for the logged-in account; without one the callback gets the error at once.
// 0x00000001410860D0
void Owner_1410860D0::sub_00000001410860D0(const Message_00000001410F2100& tTarget, const Message_0000000141118C70& tValue, const Third_1410860D0& tThird, Function_14007FF80&& tCallback)
{
    if (!HasAccount())
    {
        tCallback.Get()->Invoke(g_00000001415EAC5C);
        return;
    }
    Request_1410860D0 tRequest;
    tRequest.mutable_18()->CopyFrom(tTarget);
    tRequest.mutable_20()->CopyFrom(tValue);
    tRequest.mutable_28()->CopyFrom(tThird);
    {
        Function_14007FF80 tJob((FunctionImpl_1410860D0*)nullptr, Callable_1410860D0(this, tRequest, static_cast<Function_14007FF80&&>(tCallback)));
        sub_00000001411AEEB0(pClient->pServices->pService->nId, reinterpret_cast<const IMessage_1411AEEB0*>(&tRequest), reinterpret_cast<const Payload_1412F4B00&>(tJob));
    }
}
