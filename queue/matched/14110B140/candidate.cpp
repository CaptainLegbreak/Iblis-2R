// Sends a message for the owner's entity, with a blz::function that carries a copy of the message and the moved callback;
// when the owner has no entity yet, calls the callback with an error instead.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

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

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Payload_1413832F0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Payload_1413832F0(const Payload_1413832F0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    Payload_1413832F0(Payload_1413832F0&& tOther)
    {
        sub_000000014006B8F0(&nValue, &tOther.nValue);
    }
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

struct Callback_14110B140
{
    unsigned long long nValue;
    void* aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Callback_14110B140(const Callback_14110B140& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    Callback_14110B140(Callback_14110B140&& tOther)
    {
        sub_000000014006B8F0(&nValue, &tOther.nValue);
    }
    ~Callback_14110B140()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

extern const char g_00000001417D9270[];   // 0x00000001417D9270

// The protobuf message the job carries.
struct IMessage_141232150
{
    void** pVtbl;                               // 0x00
    void* p08;                                  // 0x08
    int nHasBits;                               // 0x10
    int nCachedSize;                            // 0x14
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20

    IMessage_141232150(const IMessage_141232150& tOther) : pVtbl((void**)((char*)g_00000001417D9270)), p08(nullptr), nHasBits(0), nCachedSize(0), p18(nullptr), p20(nullptr)
    {
        MergeFrom(tOther);
    }
    ~IMessage_141232150();   // 0x00000001411E43E0
    void MergeFrom(const IMessage_141232150& tOther);   // 0x00000001411E4BF0
};

struct Owner_14110B140;

struct __declspec(align(8)) Callable_14110B140
{
    Owner_14110B140* pOwner;                        // +0x00
    IMessage_141232150 tMessage;                  // +0x08
    Callback_14110B140 tCallback;                   // +0x30

    Callable_14110B140(Owner_14110B140* p, const IMessage_141232150& m, Callback_14110B140&& f) : pOwner(p), tMessage(m), tCallback(static_cast<Callback_14110B140&&>(f)) {}
    Callable_14110B140(Callable_14110B140&& o) : pOwner(o.pOwner), tMessage(o.tMessage), tCallback(static_cast<Callback_14110B140&&>(o.tCallback)) {}
};

struct FunctionImpl_14110B140 : FunctionImplBase, Callable_14110B140
{
	FunctionImpl_14110B140(Callable_14110B140&& tCallable) : Callable_14110B140(static_cast<Callable_14110B140&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141110B10
	void Invoke() override;   // 0x000000014110CD70
	void GetTypeInfo() override;   // 0x0000000140C6B880
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014110CCF0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110CD00
	void* GetCallable() override;   // 0x000000014005F300
};

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The generated message of three numbers that names an entity.
struct EntityId_14110B140
{
    void** pVtbl;
    void* p08;
    int nHasBits[1];                            // 0x10
    int nCachedSize;                            // 0x14
    int nLabel;                                 // 0x18
    int nEpoch;                                 // 0x1C
    int nPosition;                              // 0x20

    EntityId_14110B140() : pVtbl(g_00000001417CBF80), p08(0)
    {
        nLabel = 0; nCachedSize = 0; nPosition = 0; nEpoch = 0;
        memset(nHasBits, 0, sizeof(nHasBits));
    }
    ~EntityId_14110B140()
    {
        pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&p08);
    }
    bool operator==(const EntityId_14110B140& t) const
    {
        return nLabel == t.nLabel && nEpoch == t.nEpoch && nPosition == t.nPosition;
    }
};

struct Result_14110B140 { unsigned int nCode; };
extern const int g_00000001416D2B74;   // 0x00000001416D2B74

struct ResultCallback_14110B140
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Result_14110B140* pResult);
};

void sub_0000000141232150(unsigned int nConnection, const IMessage_141232150* pRequest, const Payload_1413832F0& tCallback);   // 0x0000000141232150

struct Service_14110B140
{
    char unk0x00[8];
    int nId;                                    // 0x08
};
struct Connection_14110B140
{
    char unk0x000[0x148];
    Service_14110B140* pService;                // 0x148
};
struct Client_14110B140
{
    char unk0x00[0xB8];
    Connection_14110B140* pConnection;          // 0xB8
};

struct Owner_14110B140
{
    void* pUnknown00;                           // 0x00
    Client_14110B140* pClient;                  // 0x08
    char unk0x10[0x30];
    EntityId_14110B140 tId;                     // 0x40
    char tSection[0x28];                        // 0x68

    void sub_000000014110B140(const IMessage_141232150& tMessage, Callback_14110B140&& tCallback);
};

// 0x000000014110B140
void Owner_14110B140::sub_000000014110B140(const IMessage_141232150& tMessage, Callback_14110B140&& tCallback)
{
    bool bIdle;
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)tSection);
    {
        EntityId_14110B140 tNone;
        bIdle = tId == tNone;
    }
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)tSection);
    if (bIdle)
    {
        ((ResultCallback_14110B140*)tCallback.Get())->Invoke((const Result_14110B140*)&g_00000001416D2B74);
    }
    else
    {
    Payload_1413832F0 tJob((FunctionImpl_14110B140*)nullptr, Callable_14110B140(this, tMessage, static_cast<Callback_14110B140&&>(tCallback)));
    sub_0000000141232150(pClient->pConnection->pService->nId, &tMessage, *(const Payload_1413832F0*)(&tJob));
    }
}
