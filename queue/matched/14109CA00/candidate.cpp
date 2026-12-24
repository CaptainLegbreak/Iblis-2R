// Binds a handler, a moved callback, a copy of a text and a copy of a message in a blz::function job, then appends the job to the owner's queue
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
    Function_14007FF80(Impl*, Callable tCallable) : nValue(1)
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

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pObject, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0

struct String_14109CA00
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18

    String_14109CA00(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    String_14109CA00(String_14109CA00&& tOther);   // 0x000000014005D040
};
struct TextView_14109CA00
{
    const char* pData;
    unsigned long long nSize;
};

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct HasBits_14109CA00
{
    unsigned int aBits[1];

    HasBits_14109CA00() { memset(aBits, 0, sizeof(aBits)); }
};

// The protobuf message the job carries.
struct Message_14109CA00
{
    void** pVtbl;                                   // 0x00
    void* pMetadata;                                // 0x08
    HasBits_14109CA00 tHasBits;                                   // 0x10
    int nCachedSize;                                // 0x14
    int nValue;                                     // 0x18

    Message_14109CA00(const Message_14109CA00& tOther) : pVtbl(g_00000001416DE3E8), pMetadata(nullptr)
    {
        nCachedSize = 0;
        nValue = 0;
        memset(&tHasBits, 0, 4);
        MergeFrom(tOther);
    }
    ~Message_14109CA00()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&pMetadata);
        pVtbl = (void**)((char*)g_000000014167F0C8);
    }
    void MergeFrom(const Message_14109CA00& tOther);   // 0x00000001410F1350
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14109CA00
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14109CA00;

struct Owner_14109CA00;

struct Head_14109CA00
{
    Function_14007FF80 tCallback;                   // +0x00
    String_14109CA00 tText;                         // +0x28

    Head_14109CA00(Function_14007FF80&& f, const TextView_14109CA00& t) : tCallback(static_cast<Function_14007FF80&&>(f)), tText(t.pData, t.nSize) {}
    Head_14109CA00(Head_14109CA00&& o) : tCallback(static_cast<Function_14007FF80&&>(o.tCallback)), tText(static_cast<String_14109CA00&&>(o.tText)) {}
    ~Head_14109CA00();   // 0x000000014108FE20
};

void sub_000000014109CBC0();   // 0x000000014109CBC0

struct __declspec(align(8)) Callable_14109CA00
{
    void (*pfnHandler)();                           // +0x00
    Head_14109CA00 tHead;                           // +0x08
    Message_14109CA00 tMessage;                     // +0x58
    Owner_14109CA00* pOwner;                        // +0x78

    Callable_14109CA00(void (*pfn)(), Function_14007FF80&& f, const TextView_14109CA00& t, const Message_14109CA00& m, Owner_14109CA00* p)
        : pfnHandler(pfn), tHead(static_cast<Function_14007FF80&&>(f), t), tMessage(m), pOwner(p) {}
    Callable_14109CA00(Callable_14109CA00&& o)
        : pfnHandler(o.pfnHandler), tHead(static_cast<Head_14109CA00&&>(o.tHead)), tMessage(o.tMessage), pOwner(o.pOwner) {}
};

struct FunctionImpl_14109CA00 : FunctionImplBase, Callable_14109CA00
{
	FunctionImpl_14109CA00(Callable_14109CA00&& tCallable) : Callable_14109CA00(static_cast<Callable_14109CA00&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x000000014109E5C0
	void Invoke() override;   // 0x000000014109E310
	void GetTypeInfo() override;   // 0x0000000141068C40
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014109E260
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014109E270
	void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_14109CA00
{
    void* pUnknown00;                               // 0x00
    JobQueue_14109CA00* pQueue;                     // 0x08

    void sub_000000014109CA00(const Message_14109CA00& tMessage, const TextView_14109CA00& tText, Function_14007FF80&& tCallback);
};

// 0x000000014109CA00
void Owner_14109CA00::sub_000000014109CA00(const Message_14109CA00& tMessage, const TextView_14109CA00& tText, Function_14007FF80&& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_14109CA00*)nullptr, Callable_14109CA00(&sub_000000014109CBC0, static_cast<Function_14007FF80&&>(tCallback), tText, tMessage, this));
    JobQueue_14109CA00* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
