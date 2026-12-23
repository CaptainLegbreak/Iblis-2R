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

struct Metadata_14110A490
{
    void* pData;

    Metadata_14110A490() : pData(nullptr) {}
    ~Metadata_14110A490() { sub_0000000140A7CCF0(this); }
};

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern void* g_00000001417D9308[];   // 0x00000001417D9308

struct IMessage_14110A490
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
    Metadata_14110A490 internal_metadata;       // 0x08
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
        ((IMessage_14110A490*)this)->Clear();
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
        ((IMessage_14110A490*)this)->Clear();
        MergeFrom(from);
    }
};

extern char g_00000001417CE248[];   // 0x00000001417CE248
struct Third_14110A490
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

    __forceinline Third_14110A490() : internal_metadata(nullptr), pVtbl((void**)g_00000001417CE248), f_20(nullptr), f_28(0), f_2c(0)
    {
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        f_18 = nullptr;
    }
    void MergeFrom(const Third_14110A490& from);   // 0x000000014119E410
    void CopyFrom(const Third_14110A490& from)
    {
        if (&from == this)
            return;
        ((IMessage_14110A490*)this)->Clear();
        MergeFrom(from);
    }
};

struct Message_00000001411EB3F0
{
    void** pVtbl;                               // 0x00
    Metadata_14110A490 internal_metadata;       // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    Message_00000001411765B0* f_18;             // 0x18
    Message_000000014119D330* f_20;             // 0x20
    Third_14110A490* f_28;           // 0x28

    __forceinline Message_00000001411EB3F0() : pVtbl((void**)((const char*)g_00000001417D9308))
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = nullptr;
        memset(has_bits, 0, sizeof(has_bits));
    }
    void MergeFrom(const Message_00000001411EB3F0& from);   // 0x00000001411EB3F0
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
    Third_14110A490* mutable_28()
    {
        has_bits[0] |= 4;
        if (f_28 == nullptr)
            f_28 = new Third_14110A490;
        return f_28;
    }
};
struct Message_1411EAC60
{
    static Message_1411EAC60* default_instance_;   // 0x0000000141E0FD50
};

// The request as the call builds it; its destructor is inlined.
struct Request_14110A490 : Message_00000001411EB3F0
{
    __forceinline ~Request_14110A490()
    {
        pVtbl = (void**)((const char*)g_00000001417D9308);
        if ((void*)this != Message_1411EAC60::default_instance_)
        {
            if (f_18)
                ((IMessage_14110A490*)f_18)->DeletingDestructor(1);
            if (f_20)
                ((IMessage_14110A490*)f_20)->DeletingDestructor(1);
            if (f_28)
                ((IMessage_14110A490*)f_28)->DeletingDestructor(1);
        }
    }
};

// The copy the callback keeps.
struct Kept_14110A490
{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits;                          // 0x10
    int nCachedSize;                            // 0x14
    void* f_18;                                 // 0x18
    void* f_20;                                 // 0x20
    unsigned long long f_28;                    // 0x28

    Kept_14110A490(const Message_00000001411EB3F0& from) : pVtbl((void**)((const char*)g_00000001417D9308)), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = 0;
        ((Message_00000001411EB3F0*)this)->MergeFrom(from);
    }
    Kept_14110A490(const Kept_14110A490& from) : Kept_14110A490((const Message_00000001411EB3F0&)from) {}
    ~Kept_14110A490();   // 0x00000001411EAC60
};

struct Lock_14110A490
{
    _RTL_CRITICAL_SECTION* pSection;

    __forceinline Lock_14110A490(_RTL_CRITICAL_SECTION* p) : pSection(p) { EnterCriticalSection(p); }
    __forceinline ~Lock_14110A490() { LeaveCriticalSection(pSection); }
};

struct Service_14110A490
{
    void* pUnknown00;
    int nId;                                    // 0x08
};
struct Services_14110A490
{
    char aUnknown00[0x148];
    Service_14110A490* pService;                // 0x148
};
struct Client_14110A490
{
    char aUnknown00[0xB8];
    Services_14110A490* pServices;              // 0xB8
};

struct Owner_14110A490;

// The callback as the call keeps it.
struct KeptCallback_14110A490
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_14110A490(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_14110A490(KeptCallback_14110A490&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_14110A490() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

struct __declspec(align(8)) Callable_14110A490
{
    Owner_14110A490* pOwner;                    // +0x00
    Kept_14110A490 tRequest;                    // +0x08
    KeptCallback_14110A490 tCallback;                 // +0x38

    Callable_14110A490(Owner_14110A490* p, const Message_00000001411EB3F0& m, Function_14008F8C0&& f) : pOwner(p), tRequest(m), tCallback(static_cast<Function_14008F8C0&&>(f)) {}
    Callable_14110A490(Callable_14110A490&& o) : pOwner(o.pOwner), tRequest(o.tRequest), tCallback(static_cast<KeptCallback_14110A490&&>(o.tCallback)) {}
};

struct FunctionImpl_14110A490 : FunctionImplBase, Callable_14110A490
{
	FunctionImpl_14110A490(Callable_14110A490&& tCallable) : Callable_14110A490(static_cast<Callable_14110A490&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141110980
	void Invoke(const int& nError) override;   // 0x000000014110D090
	void GetTypeInfo() override;   // 0x0000000140D12680
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014110D000
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110D010
	void* GetCallable() override;   // 0x000000014005F300
};

extern const int g_00000001416D2B74;   // 0x00000001416D2B74
struct IMessage_141233720;
struct Payload_1413832F0;
void sub_0000000141233720(unsigned int, IMessage_141233720 const*, Payload_1413832F0 const&);   // 0x0000000141233720

struct Owner_14110A490
{
    void* pUnknown00;                               // 0x00
    Client_14110A490* pClient;                      // 0x08
    char aUnknown10[0x30];                          // 0x10
    Message_00000001411765B0 tAccount;              // 0x40
    char tSection[0x28];                            // 0x68

    __forceinline bool HasAccount()
    {
        Lock_14110A490 tLock((_RTL_CRITICAL_SECTION*)tSection);
        return !tAccount.Equals(Message_00000001411765B0());
    }
    void sub_000000014110A490(const Message_00000001411765B0& tTarget, const Message_000000014119D330& tValue, const Third_14110A490& tThird, Function_14008F8C0&& tCallback);
};

// Sends a channel request for the logged-in account; without one the callback gets the error at once.
// 0x000000014110A490
void Owner_14110A490::sub_000000014110A490(const Message_00000001411765B0& tTarget, const Message_000000014119D330& tValue, const Third_14110A490& tThird, Function_14008F8C0&& tCallback)
{
    if (!HasAccount())
    {
        tCallback.Get()->Invoke(g_00000001416D2B74);
        return;
    }
    Request_14110A490 tRequest;
    tRequest.mutable_18()->CopyFrom(tTarget);
    tRequest.mutable_20()->CopyFrom(tValue);
    tRequest.mutable_28()->CopyFrom(tThird);
    {
        Function_14008F8C0 tJob((FunctionImpl_14110A490*)nullptr, Callable_14110A490(this, tRequest, static_cast<Function_14008F8C0&&>(tCallback)));
        sub_0000000141233720(pClient->pServices->pService->nId, reinterpret_cast<const IMessage_141233720*>(&tRequest), reinterpret_cast<const Payload_1413832F0&>(tJob));
    }
}
