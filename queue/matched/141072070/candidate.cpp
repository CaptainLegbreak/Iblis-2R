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
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_00000001416F38D8[];   // 0x00000001416F38D8
extern const char g_00000001416C50F4[];   // 0x00000001416C50F4
struct Array_1406C62B0;
// non-original: noalias on the functions that get the message or a member; the link saw that none of them keeps the address
__declspec(noalias) void sub_00000001406C62B0(Array_1406C62B0* pArray, int nRequired);   // 0x00000001406C62B0

struct Message_00000001411A0440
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

    __forceinline Message_00000001411A0440(const Message_00000001411A0440& from) : pVtbl(g_00000001416F38D8), internal_metadata(nullptr), f_18(nullptr), f_18_size(0), f_18_capacity(0)
    {
        nCachedSize = 0;
        f_2c = 0;
        f_30 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    ~Message_00000001411A0440();   // 0x000000014119FCF0
    __declspec(noalias) void MergeFrom(const Message_00000001411A0440& from);   // 0x00000001411A0440
};

// The message as this function builds it.
struct Request_141072070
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
    __forceinline Request_141072070() : pVtbl(g_00000001416F38D8), internal_metadata(nullptr), f_18(nullptr), f_18_size(0), f_18_capacity(LateZero())
    {
        nCachedSize = LateZero();
        memset(has_bits, 0, sizeof(has_bits));
        f_2c = 0;
        f_30 = 0;
    }
    __forceinline int LateZero() const { return (int)((char*)pVtbl - (char*)g_00000001416F38D8); }
    __forceinline ~Request_141072070()
    {
        pVtbl = g_00000001416F38D8;
        IAllocator* pAllocator = GetAllocator();
        if (f_18)
            pAllocator->Free(f_18);
        sub_0000000140A02FE0(&internal_metadata);
    }
    operator const Message_00000001411A0440&() const { return *(const Message_00000001411A0440*)this; }

    __forceinline void add_18(int n)
    {
        if (f_18_size == f_18_capacity)
            sub_00000001406C62B0((Array_1406C62B0*)&f_18, f_18_capacity + 1);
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

struct Ids_141072070
{
    const int* pData;                               // 0x00
    unsigned long long nSize;                       // 0x08

    const int* begin() const { return pData; }
    const int* end() const { return pData + nSize; }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141072070
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141072070;

// The callback as the job keeps it.
struct KeptCallback_141072070
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_141072070(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_141072070(KeptCallback_141072070&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_141072070()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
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
struct Object_141072070
{
    KeptCallback_141072070 tCallback;   // 0x00
    Message_00000001411A0440 tMessage;   // 0x28
    Owner_141072070* pOwner;   // 0x60

    Object_141072070(Function_14007FF80&& tCallback_, const Message_00000001411A0440& tMessage_, Owner_141072070* pOwner_)
        : tCallback(static_cast<Function_14007FF80&&>(tCallback_)), tMessage(tMessage_), pOwner(pOwner_) {}
    Object_141072070(Object_141072070&& t)
        : tCallback(static_cast<KeptCallback_141072070&&>(t.tCallback)), tMessage(static_cast<Message_00000001411A0440&&>(t.tMessage)), pOwner(t.pOwner) {}
};

struct FunctionImpl_141072070 : FunctionImplBase, Object_141072070
{
    FunctionImpl_141072070(Object_141072070&& t) : Object_141072070(static_cast<Object_141072070&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141073BA0
    void Invoke() override;   // 0x0000000141073600
    void GetTypeInfo() override;   // 0x0000000140BF1E70
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141073570
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141073580
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141072070
{
    void* pUnknown00;                               // 0x00
    JobQueue_141072070* pQueue;                            // 0x08

    void sub_0000000141072070(const Ids_141072070& tIds, void* pUnused1, void* pUnused2, Function_14007FF80 tCallback);
};

// Queues a request for the png images of the ids, two unused parameters aside.
// 0x0000000141072070
void Owner_141072070::sub_0000000141072070(const Ids_141072070& tIds, void* pUnused1, void* pUnused2, Function_14007FF80 tCallback)
{
    Request_141072070 tMessage;
    for (int nId : tIds)
        tMessage.add_18(nId);
    tMessage.set_2c(Tag("png"));
    tMessage.set_30(Tag(g_00000001416C50F4));
    Function_14007FF80 tJob((FunctionImpl_141072070*)nullptr, Object_141072070(static_cast<Function_14007FF80&&>(tCallback), tMessage, this));
    JobQueue_141072070* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
