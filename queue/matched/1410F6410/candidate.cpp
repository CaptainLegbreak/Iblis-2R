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
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_00000001417E1048[];   // 0x00000001417E1048
extern const char g_00000001417B1E14[];   // 0x00000001417B1E14
struct Array_140735FB0;
// non-original: noalias on the functions that get the message or a member; the link saw that none of them keeps the address
__declspec(noalias) void sub_0000000140735FB0(Array_140735FB0* pArray, int nRequired);   // 0x0000000140735FB0

struct Message_0000000141224CB0
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int* f_18;                                      // 0x18
    int f_18_size;                                  // 0x20
    int f_18_capacity;                              // 0x24
    int f_18_cached;                                // 0x28
    unsigned int f_2c;                              // 0x2C
    unsigned int f_30;                              // 0x30

    __forceinline Message_0000000141224CB0(const Message_0000000141224CB0& from) : pVtbl(g_00000001417E1048), internal_metadata(nullptr), f_18(nullptr), f_18_size(0), f_18_capacity(0)
    {
        nCachedSize = 0;
        f_2c = 0;
        f_30 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    ~Message_0000000141224CB0();   // 0x0000000141224560
    __declspec(noalias) void MergeFrom(const Message_0000000141224CB0& from);   // 0x0000000141224CB0
};

// The message as this function builds it.
struct Request_1410F6410
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    int* f_18;                                      // 0x18
    int f_18_size;                                  // 0x20
    int f_18_capacity;                              // 0x24
    int f_18_cached;                                // 0x28
    unsigned int f_2c;                              // 0x2C
    unsigned int f_30;                              // 0x30

    // non-original: two of the zeros as a difference of the table's address with itself, which the compiler folds late
    __forceinline Request_1410F6410() : pVtbl(g_00000001417E1048), internal_metadata(nullptr), f_18(nullptr), f_18_size(0), f_18_capacity(LateZero())
    {
        nCachedSize = LateZero();
        memset(has_bits, 0, sizeof(has_bits));
        f_2c = 0;
        f_30 = 0;
    }
    __forceinline int LateZero() const { return (int)((char*)pVtbl - (char*)g_00000001417E1048); }
    __forceinline ~Request_1410F6410()
    {
        pVtbl = g_00000001417E1048;
        IAllocator* pAllocator = GetAllocator();
        if (f_18)
            pAllocator->Free(f_18);
        sub_0000000140A7CCF0(&internal_metadata);
    }
    operator const Message_0000000141224CB0&() const { return *(const Message_0000000141224CB0*)this; }

    __forceinline void add_18(int n)
    {
        if (f_18_size == f_18_capacity)
            sub_0000000140735FB0((Array_140735FB0*)&f_18, f_18_capacity + 1);
        f_18[f_18_size] = n;
        ++f_18_size;
    }
    __forceinline void set_2c(unsigned int n) { has_bits[0] |= 2; f_2c = n; }
    __forceinline void set_30(unsigned int n) { has_bits[0] |= 4; f_30 = n; }
};

// A tag as text to its number, first letter highest.
__forceinline unsigned int Tag(const char* sz)
{
    unsigned int n = 0;
    for (; *sz; ++sz)
        n = (n << 8) | (unsigned char)*sz;
    return n;
}

struct Ids_1410F6410
{
    const int* pData;                               // 0x00
    unsigned long long nSize;                       // 0x08

    const int* begin() const { return pData; }
    const int* end() const { return pData + nSize; }
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410F6410
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410F6410;

// The callback as the job keeps it.
struct KeptCallback_1410F6410
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_1410F6410(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_1410F6410(KeptCallback_1410F6410&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_1410F6410()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline FunctionImplBase* Get()
    {
        if (*(const unsigned char*)&nValue & 1)
            return (FunctionImplBase*)(nValue & ~1ull);
        return (FunctionImplBase*)this;
    }
};

// What the job keeps: the callback handed over, a copy of the message and its owner.
struct Object_1410F6410
{
    KeptCallback_1410F6410 tCallback;   // 0x00
    Message_0000000141224CB0 tMessage;   // 0x28
    Owner_1410F6410* pOwner;   // 0x60

    Object_1410F6410(Function_14008F8C0&& tCallback_, const Message_0000000141224CB0& tMessage_, Owner_1410F6410* pOwner_)
        : tCallback(static_cast<Function_14008F8C0&&>(tCallback_)), tMessage(tMessage_), pOwner(pOwner_) {}
    Object_1410F6410(Object_1410F6410&& t)
        : tCallback(static_cast<KeptCallback_1410F6410&&>(t.tCallback)), tMessage(static_cast<Message_0000000141224CB0&&>(t.tMessage)), pOwner(t.pOwner) {}
};

struct FunctionImpl_1410F6410 : FunctionImplBase, Object_1410F6410
{
    FunctionImpl_1410F6410(Object_1410F6410&& t) : Object_1410F6410(static_cast<Object_1410F6410&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410F7F40
    void Invoke() override;   // 0x00000001410F79A0
    void GetTypeInfo() override;   // 0x0000000140C6D2C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410F7910
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410F7920
    void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410F6410
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410F6410* pQueue;                            // 0x08

    void sub_00000001410F6410(const Ids_1410F6410& tIds, void* pUnused1, void* pUnused2, Function_14008F8C0 tCallback);
};

// Queues a request for the png images of the ids, two unused parameters aside.
// 0x00000001410F6410
void Owner_1410F6410::sub_00000001410F6410(const Ids_1410F6410& tIds, void* pUnused1, void* pUnused2, Function_14008F8C0 tCallback)
{
    Request_1410F6410 tMessage;
    for (int nId : tIds)
        tMessage.add_18(nId);
    tMessage.set_2c(Tag("png"));
    tMessage.set_30(Tag(g_00000001417B1E14));
    Function_14008F8C0 tJob((FunctionImpl_1410F6410*)nullptr, Object_1410F6410(static_cast<Function_14008F8C0&&>(tCallback), tMessage, this));
    JobQueue_1410F6410* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
