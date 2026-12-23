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
    Function_14008F8C0(Impl*, Callable tCallable) : nValue(1)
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

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pObject, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct String_141121130
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18

    String_141121130(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    String_141121130(String_141121130&& tOther);   // 0x000000014005D060
};
struct TextView_141121130
{
    const char* pData;
    unsigned long long nSize;
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct HasBits_141121130
{
    unsigned int aBits[1];

    HasBits_141121130() { memset(aBits, 0, sizeof(aBits)); }
};

// The protobuf message the job carries.
struct Message_141121130
{
    void** pVtbl;                                   // 0x00
    void* pMetadata;                                // 0x08
    HasBits_141121130 tHasBits;                                   // 0x10
    int nCachedSize;                                // 0x14
    int nValue;                                     // 0x18

    Message_141121130(const Message_141121130& tOther) : pVtbl(g_00000001417CBD98), pMetadata(nullptr)
    {
        nCachedSize = 0;
        nValue = 0;
        memset(&tHasBits, 0, 4);
        MergeFrom(tOther);
    }
    ~Message_141121130()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&pMetadata);
        pVtbl = (void**)((char*)g_000000014176C5F0);
    }
    void MergeFrom(const Message_141121130& tOther);   // 0x0000000141175800
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_141121130
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141121130;

struct Owner_141121130;

struct Head_141121130
{
    Function_14008F8C0 tCallback;                   // +0x00
    String_141121130 tText;                         // +0x28

    Head_141121130(Function_14008F8C0&& f, const TextView_141121130& t) : tCallback(static_cast<Function_14008F8C0&&>(f)), tText(t.pData, t.nSize) {}
    Head_141121130(Head_141121130&& o) : tCallback(static_cast<Function_14008F8C0&&>(o.tCallback)), tText(static_cast<String_141121130&&>(o.tText)) {}
    ~Head_141121130();   // 0x0000000141114250
};

void sub_00000001411212F0();   // 0x00000001411212F0

struct __declspec(align(8)) Callable_141121130
{
    void (*pfnHandler)();                           // +0x00
    Head_141121130 tHead;                           // +0x08
    Message_141121130 tMessage;                     // +0x58
    Owner_141121130* pOwner;                        // +0x78

    Callable_141121130(void (*pfn)(), Function_14008F8C0&& f, const TextView_141121130& t, const Message_141121130& m, Owner_141121130* p)
        : pfnHandler(pfn), tHead(static_cast<Function_14008F8C0&&>(f), t), tMessage(m), pOwner(p) {}
    Callable_141121130(Callable_141121130&& o)
        : pfnHandler(o.pfnHandler), tHead(static_cast<Head_141121130&&>(o.tHead)), tMessage(o.tMessage), pOwner(o.pOwner) {}
};

struct FunctionImpl_141121130 : FunctionImplBase, Callable_141121130
{
	FunctionImpl_141121130(Callable_141121130&& tCallable) : Callable_141121130(static_cast<Callable_141121130&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;   // 0x0000000141122CF0
	void Invoke() override;   // 0x0000000141122A40
	void GetTypeInfo() override;   // 0x00000001410ECF20
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141122990
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001411229A0
	void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_141121130
{
    void* pUnknown00;                               // 0x00
    JobQueue_141121130* pQueue;                     // 0x08

    void sub_0000000141121130(const Message_141121130& tMessage, const TextView_141121130& tText, Function_14008F8C0&& tCallback);
};

// 0x0000000141121130
void Owner_141121130::sub_0000000141121130(const Message_141121130& tMessage, const TextView_141121130& tText, Function_14008F8C0&& tCallback)
{
    Function_14008F8C0 tJob((FunctionImpl_141121130*)nullptr, Callable_141121130(&sub_00000001411212F0, static_cast<Function_14008F8C0&&>(tCallback), tText, tMessage, this));
    JobQueue_141121130* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
