// Binds a request (two names, two messages, a list of options and a callback) to the owner, wraps it in a blz::function job, then
// appends the job to the owner's queue under its lock and wakes one waiting worker.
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
        ::new (pWhere) Impl(tCallable);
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

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: pData isn't owned
    unsigned long long aBuffer[2];              // 0x18  0x10 characters

    String_1400357E0(const String_1400357E0& tOther);
    __forceinline ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }

extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

struct Message_00000001410F1350
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18

    __forceinline Message_00000001410F1350(const Message_00000001410F1350& tOther) : pVtbl(g_00000001416DE3E8), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001410F1350& tFrom);   // 0x00000001410F1350
};
struct Message_00000001410F2100
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits[1];                       // 0x10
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
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001410F2100& tFrom);   // 0x00000001410F2100
};

struct List_1406B48B0;
void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedPtrField_141088680
{
    void** elements_;                           // 0x00
    int current_size_;                          // 0x08
    int allocated_size_;                        // 0x0C
    int total_size_;                            // 0x10

    __forceinline RepeatedPtrField_141088680(const RepeatedPtrField_141088680& other) : elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0)
    {
        CopyFrom(other);
    }
    __forceinline void CopyFrom(const RepeatedPtrField_141088680& other)
    {
        if (&other == this)
            return;
        sub_00000001406B48B0((List_1406B48B0*)this);
        MergeFrom(other);
    }
    void MergeFrom(const RepeatedPtrField_141088680& other);   // 0x0000000141088680
};

struct Owner_14109A680;

// The bound arguments, last first: a tuple derives from the tuple of the arguments after its first.
struct Arguments_14109A680
{
    Function_14007FF80 tCallback;               // 0x00
    RepeatedPtrField_141088680 tOptions;        // 0x28
    String_1400357E0 tSecondName;               // 0x40
    Message_00000001410F2100 tFirst;                   // 0x68
    Message_00000001410F1350 tSecond;                  // 0x90

    __forceinline Arguments_14109A680(const Function_14007FF80& f, const RepeatedPtrField_141088680& r, const String_1400357E0& s, const Message_00000001410F2100& m1, const Message_00000001410F1350& m2)
        : tCallback(f), tOptions(r), tSecondName(s), tFirst(m1), tSecond(m2) {}
    ~Arguments_14109A680();   // 0x000000014109A880
};

typedef void (*Handler_14109A680)();
void sub_000000014109A950();   // 0x000000014109A950

struct Bound_14109A680
{
    Handler_14109A680 pfnHandler;               // 0x00
    Arguments_14109A680 tArguments;             // 0x08
    String_1400357E0 tName;                     // 0xB8
    Owner_14109A680* pOwner;                    // 0xE0

    __forceinline Bound_14109A680(Handler_14109A680 pfn, Owner_14109A680* p, const String_1400357E0& s1, const Message_00000001410F1350& m2, const Message_00000001410F2100& m1, const String_1400357E0& s2, const RepeatedPtrField_141088680& r, const Function_14007FF80& f)
        : pfnHandler(pfn), tArguments(f, r, s2, m1, m2), tName(s1), pOwner(p) {}
};

struct FunctionImpl_14109A680
{
    void* pVtbl;                                // 0x00
    unsigned long long aBound[0xE8 / 8];        // 0x08

    FunctionImpl_14109A680(const Bound_14109A680& tBound);   // 0x000000014109B730
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_14109A680
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14109A680
{
    void* pUnknown00;                               // 0x00
    JobQueue_14109A680* pQueue;                     // 0x08

    void sub_000000014109A680(const String_1400357E0& tName, const Message_00000001410F1350& tSecond, const Message_00000001410F2100& tFirst, const String_1400357E0& tSecondName, const RepeatedPtrField_141088680& tOptions, const Function_14007FF80& tCallback);
};

// 0x000000014109A680
void Owner_14109A680::sub_000000014109A680(const String_1400357E0& tName, const Message_00000001410F1350& tSecond, const Message_00000001410F2100& tFirst, const String_1400357E0& tSecondName, const RepeatedPtrField_141088680& tOptions, const Function_14007FF80& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_14109A680*)nullptr, Bound_14109A680(sub_000000014109A950, this, tName, tSecond, tFirst, tSecondName, tOptions, tCallback));
    JobQueue_14109A680* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
