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
extern void* g_00000001416E83D8[];   // 0x00000001416E83D8

struct Message_0000000141155930
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    void** elements_;                               // 0x18
    int current_size_;                              // 0x20
    int allocated_size_;                            // 0x24
    int total_size_;                                // 0x28
    int nPadding2C;                                 // 0x2C
    int f_30;                                       // 0x30

    __forceinline Message_0000000141155930(const Message_0000000141155930& from) : pVtbl((const char*)g_00000001416E83D8), internal_metadata(nullptr), elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0)
    {
        nCachedSize = 0;
        f_30 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141155930& from);   // 0x0000000141155930
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14109F3A0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14109F3A0;

// The callback as the job keeps it.
struct KeptCallback_14109F3A0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_14109F3A0(const Function_14007FF80& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    KeptCallback_14109F3A0(const KeptCallback_14109F3A0& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_14109F3A0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner and copies of the message and the callback.
struct Object_14109F520
{
    Owner_14109F3A0* pOwner;                        // 0x00
    Message_0000000141155930 tMessage;              // 0x08
    KeptCallback_14109F3A0 tCallback;               // 0x40

    Object_14109F520(Owner_14109F3A0* o, const Message_0000000141155930& m, const Function_14007FF80& f) : pOwner(o), tMessage(m), tCallback(f) {}
    Object_14109F520(Object_14109F520&& t) : pOwner(t.pOwner), tMessage(t.tMessage), tCallback(t.tCallback) {}
    ~Object_14109F520();   // 0x000000014109F520
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_14109F3A0 : FunctionImplBase, Object_14109F520
{
    FunctionImpl_14109F3A0(Object_14109F520&& t) : Object_14109F520(static_cast<Object_14109F520&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410A0DC0
    void Invoke() override;   // 0x00000001410A0C30
    void GetTypeInfo() override;   // 0x0000000140BF1E70
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410A0BA0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410A0BB0
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_14109F3A0
{
    void* pUnknown00;                               // 0x00
    JobQueue_14109F3A0* pQueue;                     // 0x08

    void sub_000000014109F3A0(const Message_0000000141155930& tMessage, const Function_14007FF80& tCallback);
};

// Queues a job that keeps copies of the message and the callback.
// 0x000000014109F3A0
void Owner_14109F3A0::sub_000000014109F3A0(const Message_0000000141155930& tMessage, const Function_14007FF80& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_14109F3A0*)nullptr, Object_14109F520(this, tMessage, tCallback));
    JobQueue_14109F3A0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
