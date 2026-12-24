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

struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pVariable);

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
struct Function_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007FF80(const Function_14007FF80& tOther) : nValue(1)
    {
        sub_000000014007FF80(&nValue, &tOther.nValue);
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

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005CDB0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    String_000000014005CDB0() {}
    __forceinline String_000000014005CDB0(const String_000000014005CDB0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
};

struct Event_14106DC90
{
    String_000000014005CDB0 tFirst;                 // 0x00
    String_000000014005CDB0 tSecond;                // 0x28
    unsigned long long n50;                         // 0x50
    unsigned long long n58;                         // 0x58
    int nState;                                     // 0x60
    int n64;                                        // 0x64
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14106DC90
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14106DC90;

// The callback as the job keeps it.
struct KeptCallback_14106DC90
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_14106DC90(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_14106DC90(KeptCallback_14106DC90&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_14106DC90() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: the owner, a copy of the event and the callback handed over.
struct Object_14106F6A0
{
    Owner_14106DC90* pOwner;   // 0x00
    Event_14106DC90 tEvent;   // 0x08
    KeptCallback_14106DC90 tCallback;   // 0x70

    Object_14106F6A0(Owner_14106DC90* pOwner_, const Event_14106DC90& tEvent_, Function_14007FF80&& tCallback_)
        : pOwner(pOwner_), tEvent(tEvent_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Object_14106F6A0(Object_14106F6A0&& t)
        : pOwner(t.pOwner), tEvent(static_cast<Event_14106DC90&&>(t.tEvent)), tCallback(static_cast<KeptCallback_14106DC90&&>(t.tCallback)) {}
    ~Object_14106F6A0();   // 0x000000014106F6A0
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_14106DC90 : FunctionImplBase, Object_14106F6A0
{
    FunctionImpl_14106DC90(Object_14106F6A0&& t) : Object_14106F6A0(static_cast<Object_14106F6A0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141071470
    void Invoke() override;   // 0x0000000141070D20
    void GetTypeInfo() override;   // 0x000000014007EFC0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141070C80
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141070C90
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_14106DC90
{
    void* pUnknown00;                               // 0x00
    JobQueue_14106DC90* pQueue;                            // 0x08
};

// What the callback holds that this function answers: the owner and the callback to pass on.
struct Callback_14106DC90
{
    Owner_14106DC90* pOwner;                        // 0x00
    Function_14007FF80 tCallback;                   // 0x08

    void sub_000000014106DC90(const Event_14106DC90& tEvent);
};

// Queues a job with a copy of the event and the callback, unless the event's state is 5 or 6.
// 0x000000014106DC90
void Callback_14106DC90::sub_000000014106DC90(const Event_14106DC90& tEvent)
{
    if (tEvent.nState == 5 || tEvent.nState == 6)
        return;
    Owner_14106DC90* pOwner = this->pOwner;
    Function_14007FF80 tJob((FunctionImpl_14106DC90*)nullptr, Object_14106F6A0(pOwner, tEvent, static_cast<Function_14007FF80&&>(tCallback)));
    JobQueue_14106DC90* pQueue = pOwner->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
