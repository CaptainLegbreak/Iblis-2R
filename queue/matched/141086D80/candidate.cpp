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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007FF80(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Payload_1412F4B00
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Payload_1412F4B00(const Payload_1412F4B00& tOther) : nValue(1)
    {
        sub_000000014007FF80(&nValue, &tOther.nValue);
    }
    Payload_1412F4B00(Payload_1412F4B00&& tOther)
    {
        sub_00000001400660D0(&nValue, &tOther.nValue);
    }
    template <class Impl, class Callable>
    Payload_1412F4B00(Impl*, Callable&& tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007FF80(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Payload_1412F4B00()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Callback_141086D80
{
    unsigned long long nValue;
    void* aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Callback_141086D80(const Callback_141086D80& tOther) : nValue(1)
    {
        sub_000000014007FF80(&nValue, &tOther.nValue);
    }
    Callback_141086D80(Callback_141086D80&& tOther)
    {
        sub_00000001400660D0(&nValue, &tOther.nValue);
    }
    ~Callback_141086D80()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

extern const char g_00000001416EBEE0[];   // 0x00000001416EBEE0

// The protobuf message the job carries.
struct IMessage_1411AD8E0
{
    void** pVtbl;                               // 0x00
    void* p08;                                  // 0x08
    int nHasBits;                               // 0x10
    int nCachedSize;                            // 0x14
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20

    IMessage_1411AD8E0(const IMessage_1411AD8E0& tOther) : pVtbl((void**)((char*)g_00000001416EBEE0)), p08(nullptr), nHasBits(0), nCachedSize(0), p18(nullptr), p20(nullptr)
    {
        MergeFrom(tOther);
    }
    ~IMessage_1411AD8E0();   // 0x000000014115FBA0
    void MergeFrom(const IMessage_1411AD8E0& tOther);   // 0x00000001411603B0
};

struct Owner_141086D80;

struct __declspec(align(8)) Callable_141086D80
{
    Owner_141086D80* pOwner;                        // +0x00
    IMessage_1411AD8E0 tMessage;                  // +0x08
    Callback_141086D80 tCallback;                   // +0x30

    Callable_141086D80(Owner_141086D80* p, const IMessage_1411AD8E0& m, Callback_141086D80&& f) : pOwner(p), tMessage(m), tCallback(static_cast<Callback_141086D80&&>(f)) {}
    Callable_141086D80(Callable_141086D80&& o) : pOwner(o.pOwner), tMessage(o.tMessage), tCallback(static_cast<Callback_141086D80&&>(o.tCallback)) {}
};

struct FunctionImpl_141086D80 : FunctionImplBase, Callable_141086D80
{
	FunctionImpl_141086D80(Callable_141086D80&& tCallable) : Callable_141086D80(static_cast<Callable_141086D80&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014108C730
	void Invoke() override;   // 0x00000001410889B0
	void GetTypeInfo() override;   // 0x0000000140BF0430
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141088930
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141088940
	void* GetCallable() override;   // 0x000000014005F0E0
};

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001416DE220[];   // 0x00000001416DE220
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The generated message of three numbers that names an entity.
struct EntityId_141086D80
{
    void** pVtbl;
    void* p08;
    int nHasBits[1];                            // 0x10
    int nCachedSize;                            // 0x14
    int nLabel;                                 // 0x18
    int nEpoch;                                 // 0x1C
    int nPosition;                              // 0x20

    EntityId_141086D80() : pVtbl(g_00000001416DE220), p08(0)
    {
        nLabel = 0; nCachedSize = 0; nPosition = 0; nEpoch = 0;
        memset(nHasBits, 0, sizeof(nHasBits));
    }
    ~EntityId_141086D80()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&p08);
    }
    bool operator==(const EntityId_141086D80& t) const
    {
        return nLabel == t.nLabel && nEpoch == t.nEpoch && nPosition == t.nPosition;
    }
};

struct Result_141086D80 { unsigned int nCode; };
extern const int g_00000001415EAC5C;   // 0x00000001415EAC5C

struct ResultCallback_141086D80
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Result_141086D80* pResult);
};

void sub_00000001411AD8E0(unsigned int nConnection, const IMessage_1411AD8E0* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411AD8E0

struct Service_141086D80
{
    char unk0x00[8];
    int nId;                                    // 0x08
};
struct Connection_141086D80
{
    char unk0x000[0x148];
    Service_141086D80* pService;                // 0x148
};
struct Client_141086D80
{
    char unk0x00[0xB8];
    Connection_141086D80* pConnection;          // 0xB8
};

struct Owner_141086D80
{
    void* pUnknown00;                           // 0x00
    Client_141086D80* pClient;                  // 0x08
    char unk0x10[0x30];
    EntityId_141086D80 tId;                     // 0x40
    char tSection[0x28];                        // 0x68

    void sub_0000000141086D80(const IMessage_1411AD8E0& tMessage, Callback_141086D80&& tCallback);
};

// 0x0000000141086D80
void Owner_141086D80::sub_0000000141086D80(const IMessage_1411AD8E0& tMessage, Callback_141086D80&& tCallback)
{
    bool bIdle;
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)tSection);
    {
        EntityId_141086D80 tNone;
        bIdle = tId == tNone;
    }
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)tSection);
    if (bIdle)
    {
        ((ResultCallback_141086D80*)tCallback.Get())->Invoke((const Result_141086D80*)&g_00000001415EAC5C);
    }
    else
    {
    Payload_1412F4B00 tJob((FunctionImpl_141086D80*)nullptr, Callable_141086D80(this, tMessage, static_cast<Callback_141086D80&&>(tCallback)));
    sub_00000001411AD8E0(pClient->pConnection->pService->nId, &tMessage, *(const Payload_1412F4B00*)(&tJob));
    }
}
