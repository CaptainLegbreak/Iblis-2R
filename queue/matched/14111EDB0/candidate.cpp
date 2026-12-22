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

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: pData isn't owned
    unsigned long long aBuffer[2];              // 0x18  0x10 characters

    String_140035890(const String_140035890& tOther);
    __forceinline ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, p);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline String_140035890::String_140035890(const String_140035890& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Message_0000000141175800
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18

    __forceinline Message_0000000141175800(const Message_0000000141175800& tOther) : pVtbl(g_00000001417CBD98), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_0000000141175800& tFrom);   // 0x0000000141175800
};
struct Message_00000001411765B0
{
    void** pVtbl;                               // 0x00
    void* pMetadata;                            // 0x08
    unsigned aHasBits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20

    __forceinline Message_00000001411765B0(const Message_00000001411765B0& tOther) : pVtbl(g_00000001417CBF80), pMetadata(nullptr)
    {
        nCachedSize = 0;
        n18 = 0;
        n20 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        MergeFrom(tOther);
    }
    void MergeFrom(const Message_00000001411765B0& tFrom);   // 0x00000001411765B0
};

struct List_1407245B0;
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

// google::protobuf::RepeatedPtrField<T> (2.6).
struct RepeatedPtrField_14110CA40
{
    void** elements_;                           // 0x00
    int current_size_;                          // 0x08
    int allocated_size_;                        // 0x0C
    int total_size_;                            // 0x10

    __forceinline RepeatedPtrField_14110CA40(const RepeatedPtrField_14110CA40& other) : elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0)
    {
        CopyFrom(other);
    }
    __forceinline void CopyFrom(const RepeatedPtrField_14110CA40& other)
    {
        if (&other == this)
            return;
        sub_00000001407245B0((List_1407245B0*)this);
        MergeFrom(other);
    }
    void MergeFrom(const RepeatedPtrField_14110CA40& other);   // 0x000000014110CA40
};

struct Owner_14111EDB0;

// The bound arguments, last first: a tuple derives from the tuple of the arguments after its first.
struct Arguments_14111EDB0
{
    Function_14008F8C0 tCallback;               // 0x00
    RepeatedPtrField_14110CA40 tOptions;        // 0x28
    String_140035890 tSecondName;               // 0x40
    Message_00000001411765B0 tFirst;                   // 0x68
    Message_0000000141175800 tSecond;                  // 0x90

    __forceinline Arguments_14111EDB0(const Function_14008F8C0& f, const RepeatedPtrField_14110CA40& r, const String_140035890& s, const Message_00000001411765B0& m1, const Message_0000000141175800& m2)
        : tCallback(f), tOptions(r), tSecondName(s), tFirst(m1), tSecond(m2) {}
    ~Arguments_14111EDB0();   // 0x000000014111EFB0
};

typedef void (*Handler_14111EDB0)();
void sub_000000014111F080();   // 0x000000014111F080

struct Bound_14111EDB0
{
    Handler_14111EDB0 pfnHandler;               // 0x00
    Arguments_14111EDB0 tArguments;             // 0x08
    String_140035890 tName;                     // 0xB8
    Owner_14111EDB0* pOwner;                    // 0xE0

    __forceinline Bound_14111EDB0(Handler_14111EDB0 pfn, Owner_14111EDB0* p, const String_140035890& s1, const Message_0000000141175800& m2, const Message_00000001411765B0& m1, const String_140035890& s2, const RepeatedPtrField_14110CA40& r, const Function_14008F8C0& f)
        : pfnHandler(pfn), tArguments(f, r, s2, m1, m2), tName(s1), pOwner(p) {}
};

struct FunctionImpl_14111EDB0
{
    void* pVtbl;                                // 0x00
    unsigned long long aBound[0xE8 / 8];        // 0x08

    FunctionImpl_14111EDB0(const Bound_14111EDB0& tBound);   // 0x000000014111FE60
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_14111EDB0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_14111EDB0
{
    void* pUnknown00;                               // 0x00
    JobQueue_14111EDB0* pQueue;                     // 0x08

    void sub_000000014111EDB0(const String_140035890& tName, const Message_0000000141175800& tSecond, const Message_00000001411765B0& tFirst, const String_140035890& tSecondName, const RepeatedPtrField_14110CA40& tOptions, const Function_14008F8C0& tCallback);
};

// 0x000000014111EDB0
void Owner_14111EDB0::sub_000000014111EDB0(const String_140035890& tName, const Message_0000000141175800& tSecond, const Message_00000001411765B0& tFirst, const String_140035890& tSecondName, const RepeatedPtrField_14110CA40& tOptions, const Function_14008F8C0& tCallback)
{
    Function_14008F8C0 tJob((FunctionImpl_14111EDB0*)nullptr, Bound_14111EDB0(sub_000000014111F080, this, tName, tSecond, tFirst, tSecondName, tOptions, tCallback));
    JobQueue_14111EDB0* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
