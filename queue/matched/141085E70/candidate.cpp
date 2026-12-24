// Wraps copies of three messages and a moved callback in a blz::function job, then appends the job to the owner's queue
// under its lock and wakes one waiting worker.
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
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern char g_00000001416E0E48[];   // 0x00000001416E0E48

struct Message_00000001410F2100
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits;               // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
    int f_1C;                               // 0x1C
    int f_20;                               // 0x20

    __forceinline Message_00000001410F2100(const Message_00000001410F2100& from) : pVtbl(g_00000001416DE220), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_1C = 0;
        f_18 = 0;
        f_20 = 0;
        memset(&has_bits, 0, 4);
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
};

struct Message_0000000141118C70
{
    void** pVtable;                          // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* f_18;                             // 0x18
    unsigned int f_20;                      // 0x20
    unsigned int f_24;                      // 0x24

    __forceinline Message_0000000141118C70(const Message_0000000141118C70& from) : pVtable((void**)((char*)((const char*)g_00000001416E0F88))), internal_metadata(nullptr)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = 0;
        f_24 = 0;
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
};

struct Message_0000000141119D50
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* f_18;                             // 0x18
    void* f_20;                             // 0x20, a repeated field
    int f_28;                               // 0x28
    int f_2C;                               // 0x2C
    void* f_30;                             // 0x30

    __forceinline Message_0000000141119D50(const Message_0000000141119D50& from) : pVtbl((void**)g_00000001416E0E48), internal_metadata(nullptr), f_20(nullptr), f_28(0), f_2C(0)
    {
        has_bits = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141119D50& from);   // 0x0000000141119D50
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141085E70
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141085E70;

// The callback as the job keeps it.
struct KeptCallback_141085E70
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141085E70(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_141085E70() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner, the three messages and the callback.
struct Bound_14108B8F0
{
    Owner_141085E70* pOwner;                        // 0x00
    Message_00000001410F2100 tFirst;                // 0x08
    Message_0000000141118C70 tSecond;               // 0x30
    Message_0000000141119D50 tThird;                // 0x58
    KeptCallback_141085E70 tCallback;               // 0x90

    Bound_14108B8F0(Owner_141085E70* p, const Message_00000001410F2100& a, const Message_0000000141118C70& b, const Message_0000000141119D50& c, Function_14007FF80&& f)
        : pOwner(p), tFirst(a), tSecond(b), tThird(c), tCallback(static_cast<Function_14007FF80&&>(f)) {}
    ~Bound_14108B8F0();   // 0x0000000141086010
    // iblis: differs its own unit names the class after the destructor's address
};

struct Impl_14108B8F0 : FunctionImplBase
{
    char aBound[0xB8];                              // 0x08

    Impl_14108B8F0(Bound_14108B8F0&& t);   // 0x000000014108B8F0
    void* Destroy(unsigned int nFlags) override;   // 0x000000014108C530
    void Invoke() override;   // 0x0000000141088E00
    void GetTypeInfo() override;   // 0x00000001405D36C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141088D10
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141088D20
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141085E70
{
    void* pUnknown00;                               // 0x00
    JobQueue_141085E70* pQueue;                     // 0x08

    void sub_0000000141085E70(const Message_00000001410F2100& tFirst, const Message_0000000141118C70& tSecond, const Message_0000000141119D50& tThird, Function_14007FF80&& tCallback);
};

// 0x0000000141085E70
void Owner_141085E70::sub_0000000141085E70(const Message_00000001410F2100& tFirst, const Message_0000000141118C70& tSecond, const Message_0000000141119D50& tThird, Function_14007FF80&& tCallback)
{
    Function_14007FF80 tJob((Impl_14108B8F0*)nullptr, Bound_14108B8F0(this, tFirst, tSecond, tThird, static_cast<Function_14007FF80&&>(tCallback)));
    JobQueue_141085E70* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
