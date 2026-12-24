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

inline void* AllocPayload_141073600(size_t nSize)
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

// The copy of a blz::function.
struct Payload_1410B91F0
{
    unsigned long long aValue[5];
    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* sub_000000014007F240(unsigned int nFlags);   // 0x000000014005F160
	virtual void sub_00000001410737B0() = 0;
	virtual void sub_000000014007E850() = 0;
	virtual FunctionImplBase* sub_0000000141073730(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* sub_0000000141073770(FunctionStorage& tWhere) = 0;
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
    Payload_1412F4B00(const Payload_1412F4B00& tOther) { ::new ((void*)this) Payload_1410B91F0((const Payload_1410B91F0&)tOther); }
    Payload_1412F4B00(Payload_1412F4B00&& tOther) { ::new ((void*)this) Payload_1410B91F0((const Payload_1410B91F0&)tOther); }
    template <class Impl, class Callable>
    Payload_1412F4B00(Impl*, Callable tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_141073600(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Payload_1412F4B00()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->sub_000000014007F240(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// The job: the callback it calls.
struct Callable_141073600
{
    Payload_1412F4B00 tCallback;                   // +0x00

    Callable_141073600(const Payload_1412F4B00& f) : tCallback(f) {}
    Callable_141073600(Callable_141073600&& other) : tCallback(static_cast<Payload_1412F4B00&&>(other.tCallback)) {}
};

struct FunctionImpl_141073600 : FunctionImplBase, Callable_141073600
{
	FunctionImpl_141073600(Callable_141073600&& tCallable) : Callable_141073600(static_cast<Callable_141073600&&>(tCallable)) {}
	void* sub_000000014007F240(unsigned int nFlags) override;   // 0x000000014007F240
	void sub_00000001410737B0() override;   // 0x00000001410737B0
	void sub_000000014007E850() override;   // 0x000000014007E850
	FunctionImplBase* sub_0000000141073730(FunctionStorage& tWhere) const override;   // 0x0000000141073730
	FunctionImplBase* sub_0000000141073770(FunctionStorage& tWhere) override;   // 0x0000000141073770
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct IMessage_1411A13F0;
void sub_00000001411A13F0(unsigned int nConnection, const IMessage_1411A13F0* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411A13F0

struct Connection_141073600
{
    char unk0x00[0x08];
    int nId;                                        // 0x08
};
struct Session_141073600
{
    char unk0x000[0x148];
    Connection_141073600* pConnection;              // 0x148
};
struct Client_141073600
{
    char unk0x00[0xB8];
    Session_141073600* pSession;                    // 0xB8
};
struct Owner_141073600
{
    void* p00;
    Client_141073600* pClient;                      // 0x08
};
// What the outer callable captured: the callback to run when done, the request and the owner.
struct Request_141073600
{
    Payload_1412F4B00 fnDone;                      // 0x00
    char tRequest[0x38];                            // 0x28
    Owner_141073600* pOwner;                        // 0x60
};
struct RequestImpl_141073600
{
    void* pVtbl;                                    // 0x00
    Request_141073600 tCallable;                    // 0x08

    void Invoke();
};

inline void Send_141073600(Request_141073600& tRequest)
{
    Payload_1412F4B00 tJob((FunctionImpl_141073600*)nullptr, Callable_141073600(tRequest.fnDone));
    sub_00000001411A13F0(tRequest.pOwner->pClient->pSession->pConnection->nId, (const IMessage_1411A13F0*)tRequest.tRequest, *(const Payload_1412F4B00*)(&tJob));
}

// The call operator of a blz::function's implementation: sends the captured request with a copy of its callback.
// 0x0000000141073600
void RequestImpl_141073600::Invoke()
{
    Send_141073600(tCallable);
}
