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
struct Function_14008F8C0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(const Function_14008F8C0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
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

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005CDA0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    String_000000014005CDA0() {}
    __forceinline String_000000014005CDA0(const String_000000014005CDA0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
};

struct Event_1410F1F70
{
    String_000000014005CDA0 tFirst;                 // 0x00
    String_000000014005CDA0 tSecond;                // 0x28
    unsigned long long n50;                         // 0x50
    unsigned long long n58;                         // 0x58
    int nState;                                     // 0x60
    int n64;                                        // 0x64
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410F1F70
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410F1F70;

// The callback as the job keeps it.
struct KeptCallback_1410F1F70
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1410F1F70(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_1410F1F70(KeptCallback_1410F1F70&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_1410F1F70() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: the owner, a copy of the event and the callback handed over.
struct Object_1410F3980
{
    Owner_1410F1F70* pOwner;   // 0x00
    Event_1410F1F70 tEvent;   // 0x08
    KeptCallback_1410F1F70 tCallback;   // 0x70

    Object_1410F3980(Owner_1410F1F70* pOwner_, const Event_1410F1F70& tEvent_, Function_14008F8C0&& tCallback_)
        : pOwner(pOwner_), tEvent(tEvent_), tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Object_1410F3980(Object_1410F3980&& t)
        : pOwner(t.pOwner), tEvent(static_cast<Event_1410F1F70&&>(t.tEvent)), tCallback(static_cast<KeptCallback_1410F1F70&&>(t.tCallback)) {}
    ~Object_1410F3980();   // 0x00000001410F3980
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_1410F1F70 : FunctionImplBase, Object_1410F3980
{
    FunctionImpl_1410F1F70(Object_1410F3980&& t) : Object_1410F3980(static_cast<Object_1410F3980&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410F57E0
    void Invoke() override;   // 0x00000001410F5060
    void GetTypeInfo() override;   // 0x000000014008EA40
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410F4FC0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410F4FD0
    void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410F1F70
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410F1F70* pQueue;                            // 0x08
};

// What the callback holds that this function answers: the owner and the callback to pass on.
struct Callback_1410F1F70
{
    Owner_1410F1F70* pOwner;                        // 0x00
    Function_14008F8C0 tCallback;                   // 0x08

    void sub_00000001410F1F70(const Event_1410F1F70& tEvent);
};

// Queues a job with a copy of the event and the callback, unless the event's state is 5 or 6.
// 0x00000001410F1F70
void Callback_1410F1F70::sub_00000001410F1F70(const Event_1410F1F70& tEvent)
{
    if (tEvent.nState == 5 || tEvent.nState == 6)
        return;
    Owner_1410F1F70* pOwner = this->pOwner;
    Function_14008F8C0 tJob((FunctionImpl_1410F1F70*)nullptr, Object_1410F3980(pOwner, tEvent, static_cast<Function_14008F8C0&&>(tCallback)));
    JobQueue_1410F1F70* pQueue = pOwner->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
