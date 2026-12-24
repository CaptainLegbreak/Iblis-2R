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
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Message_00000001410F2100
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits;                          // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    __forceinline Message_00000001410F2100(const Message_00000001410F2100& tOther) : pVtbl(g_00000001416DE220), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        n20 = 0;
        n1C = 0;
        memset(&aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001410F2100& tFrom);   // 0x00000001410F2100
};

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

struct OptionalValue_141086530
{
    unsigned long long nValue;                      // 0x00
    bool bSet;                                      // 0x08

    OptionalValue_141086530(const OptionalValue_141086530& t) : bSet(t.bSet)
    {
        if (bSet)
            nValue = t.nValue;
    }
    ~OptionalValue_141086530() { bSet = false; }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141086530
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141086530;

// The callback as the job keeps it.
struct KeptCallback_141086530
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141086530(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_141086530(KeptCallback_141086530&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_141086530() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner, copies of the message, the name and the optional value, and the callback handed over.
struct Object_141086700
{
    Owner_141086530* pOwner;   // 0x00
    Message_00000001410F2100 tMessage;   // 0x08
    String_000000014005CDB0 tName;   // 0x30
    OptionalValue_141086530 tValue;   // 0x58
    KeptCallback_141086530 tCallback;   // 0x68

    Object_141086700(Owner_141086530* pOwner_, const Message_00000001410F2100& tMessage_, const String_000000014005CDB0& tName_, const OptionalValue_141086530& tValue_, Function_14007FF80&& tCallback_)
        : pOwner(pOwner_), tMessage(tMessage_), tName(tName_), tValue(tValue_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Object_141086700(Object_141086700&& t)
        : pOwner(t.pOwner), tMessage(static_cast<Message_00000001410F2100&&>(t.tMessage)), tName(static_cast<String_000000014005CDB0&&>(t.tName)), tValue(static_cast<OptionalValue_141086530&&>(t.tValue)), tCallback(static_cast<KeptCallback_141086530&&>(t.tCallback)) {}
    ~Object_141086700();   // 0x0000000141086700
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_141086530 : FunctionImplBase, Object_141086700
{
    FunctionImpl_141086530(Object_141086700&& t) : Object_141086700(static_cast<Object_141086700&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014108C630
    void Invoke() override;   // 0x0000000141088C00
    void GetTypeInfo() override;   // 0x0000000140BF09E0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141088B50
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141088B60
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141086530
{
    void* pUnknown00;                               // 0x00
    JobQueue_141086530* pQueue;                            // 0x08

    void sub_0000000141086530(const Message_00000001410F2100& tMessage, const String_000000014005CDB0& tName, OptionalValue_141086530 tValue, Function_14007FF80&& tCallback);
};

// Queues a job that keeps copies of the message, the name and the optional value and takes over the callback.
// 0x0000000141086530
void Owner_141086530::sub_0000000141086530(const Message_00000001410F2100& tMessage, const String_000000014005CDB0& tName, OptionalValue_141086530 tValue, Function_14007FF80&& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_141086530*)nullptr, Object_141086700(this, tMessage, tName, tValue, static_cast<Function_14007FF80&&>(tCallback)));
    JobQueue_141086530* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
