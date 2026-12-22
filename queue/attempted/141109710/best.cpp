// Wraps a copy of two messages, a value and a callback in a blz::function job, then appends the job to the owner's
// queue under its lock and wakes one waiting worker.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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
    unsigned char aInline[0x20];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008F8C0(const Function_14008F8C0& tOther) : nValue(1)
    {
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    Function_14008F8C0() : nValue(1)
    {
    }
    template <class Impl, class Callable>
    void Emplace(Impl*, const Callable& tCallable)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008F8C0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(tCallable);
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

struct Payload_14113D830
{
    unsigned long long nValue;
    void* p08;
    void* p10;
    void* p18;
    void* p20;

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern const char g_00000001417CE390[];   // 0x00000001417CE390

struct Message_00000001411765B0
{
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
    Message_00000001411765B0(const Message_00000001411765B0& from)
    {
        pVtbl = g_00000001417CBF80;
        internal_metadata = nullptr;
        nCachedSize = 0;
        f_18 = 0;
        f_1c = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }

    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned has_bits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
    int f_1c;                               // 0x1C
    int f_20;                               // 0x20
};

struct Message_000000014119D330
{
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
    Message_000000014119D330(const Message_000000014119D330& from)
    {
        internal_metadata = nullptr;
        pVtable = (void**)g_00000001417CE390;
        _ReadWriteBarrier();
        p10 = nullptr;
        f_18 = nullptr;
        p20 = nullptr;
        MergeFrom(from);
    }

    void** pVtable;                         // 0x00
    void* internal_metadata;                // 0x08
    void* p10;                              // 0x10
    void* f_18;                             // 0x18
    void* p20;                              // 0x20
};


struct Bound_14110FA70
{
    unsigned long long nId;                 // 0x00
    Message_00000001411765B0 tObject;       // 0x08
    Message_000000014119D330 tValue;        // 0x30
    unsigned long long nValue;              // 0x58
    Payload_14113D830 tPayload;             // 0x60

    Bound_14110FA70(unsigned long long nOwner, const Message_00000001411765B0& tFromObject, const Message_000000014119D330& tFromValue, unsigned long long n, const Payload_14113D830& tFromPayload)
        : nId(nOwner), tObject(tFromObject), tValue(tFromValue), nValue(n), tPayload(tFromPayload)
    {
    }
    ~Bound_14110FA70();   // 0x0000000141109880
    // iblis: differs the verified destructor is declared as a free function over the same layout
};

struct Event14110FA70
{
    void** pVTable;                         // 0x00
    Bound_14110FA70 tBound;                 // 0x08

    Event14110FA70(const Bound_14110FA70& tSource);   // 0x000000014110FA70
    // iblis: differs the verified constructor is declared as a free function returning the event
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410EF910
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30

    void Push(const Function_14008F8C0& tJob)
    {
        AcquireSRWLockExclusive(&tLock);
        ::new (sub_000000014009A6D0((Deque_000000014009A570*)tJobs)) Function_14008F8C0(tJob);
        ReleaseSRWLockExclusive(&tLock);
        WakeConditionVariable(&tWake);
    }
};

struct Owner_141109710
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410EF910* pQueue;                     // 0x08

    void sub_0000000141109710(const Message_00000001411765B0& tObject, const Message_000000014119D330& tValue, unsigned long long nValue, const Payload_14113D830& tPayload);
};

// 0x0000000141109710
void Owner_141109710::sub_0000000141109710(const Message_00000001411765B0& tObject, const Message_000000014119D330& tValue, unsigned long long nValue, const Payload_14113D830& tPayload)
{
    Function_14008F8C0 tJob;
    tJob.Emplace((Event14110FA70*)nullptr, Bound_14110FA70((unsigned long long)this, tObject, tValue, nValue, tPayload));
    pQueue->Push(tJob);
}
