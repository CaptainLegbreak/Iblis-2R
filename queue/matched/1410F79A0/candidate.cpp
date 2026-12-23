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

inline void* AllocPayload_1410F79A0(size_t nSize)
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

// The copy of a blz::function.
struct Payload_14113D830
{
    unsigned long long aValue[5];
    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* sub_000000014008ECC0(unsigned int nFlags);   // 0x000000014005F380
	virtual void sub_00000001410F7B50() = 0;
	virtual void sub_000000014008E2D0() = 0;
	virtual FunctionImplBase* sub_00000001410F7AD0(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* sub_00000001410F7B10(FunctionStorage& tWhere) = 0;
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
    Payload_1413832F0(const Payload_1413832F0& tOther) { ::new ((void*)this) Payload_14113D830((const Payload_14113D830&)tOther); }
    Payload_1413832F0(Payload_1413832F0&& tOther) { ::new ((void*)this) Payload_14113D830((const Payload_14113D830&)tOther); }
    template <class Impl, class Callable>
    Payload_1413832F0(Impl*, Callable tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_1410F79A0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Payload_1413832F0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->sub_000000014008ECC0(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

// The job: the callback it calls.
struct Callable_1410F79A0
{
    Payload_1413832F0 tCallback;                   // +0x00

    Callable_1410F79A0(const Payload_1413832F0& f) : tCallback(f) {}
    Callable_1410F79A0(Callable_1410F79A0&& other) : tCallback(static_cast<Payload_1413832F0&&>(other.tCallback)) {}
};

struct FunctionImpl_1410F79A0 : FunctionImplBase, Callable_1410F79A0
{
	FunctionImpl_1410F79A0(Callable_1410F79A0&& tCallable) : Callable_1410F79A0(static_cast<Callable_1410F79A0&&>(tCallable)) {}
	void* sub_000000014008ECC0(unsigned int nFlags) override;   // 0x000000014008ECC0
	void sub_00000001410F7B50() override;   // 0x00000001410F7B50
	void sub_000000014008E2D0() override;   // 0x000000014008E2D0
	FunctionImplBase* sub_00000001410F7AD0(FunctionStorage& tWhere) const override;   // 0x00000001410F7AD0
	FunctionImplBase* sub_00000001410F7B10(FunctionStorage& tWhere) override;   // 0x00000001410F7B10
	void* GetCallable() override;   // 0x000000014005F300
};

struct IMessage_141225C60;
void sub_0000000141225C60(unsigned int nConnection, const IMessage_141225C60* pRequest, const Payload_1413832F0& tCallback);   // 0x0000000141225C60

struct Connection_1410F79A0
{
    char unk0x00[0x08];
    int nId;                                        // 0x08
};
struct Session_1410F79A0
{
    char unk0x000[0x148];
    Connection_1410F79A0* pConnection;              // 0x148
};
struct Client_1410F79A0
{
    char unk0x00[0xB8];
    Session_1410F79A0* pSession;                    // 0xB8
};
struct Owner_1410F79A0
{
    void* p00;
    Client_1410F79A0* pClient;                      // 0x08
};
// What the outer callable captured: the callback to run when done, the request and the owner.
struct Request_1410F79A0
{
    Payload_1413832F0 fnDone;                      // 0x00
    char tRequest[0x38];                            // 0x28
    Owner_1410F79A0* pOwner;                        // 0x60
};
struct RequestImpl_1410F79A0
{
    void* pVtbl;                                    // 0x00
    Request_1410F79A0 tCallable;                    // 0x08

    void Invoke();
};

inline void Send_1410F79A0(Request_1410F79A0& tRequest)
{
    Payload_1413832F0 tJob((FunctionImpl_1410F79A0*)nullptr, Callable_1410F79A0(tRequest.fnDone));
    sub_0000000141225C60(tRequest.pOwner->pClient->pSession->pConnection->nId, (const IMessage_141225C60*)tRequest.tRequest, *(const Payload_1413832F0*)(&tJob));
}

// The call operator of a blz::function's implementation: sends the captured request with a copy of its callback.
// 0x00000001410F79A0
void RequestImpl_1410F79A0::Invoke()
{
    Send_1410F79A0(tCallable);
}
