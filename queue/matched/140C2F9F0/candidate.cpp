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
struct String_140035890
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
};
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Takes the memory from the game's allocator.
inline void* operator new(unsigned long long nSize, IAllocator* pAllocator) noexcept { return pAllocator->Allocate(nSize, 0x10); }

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
extern void* g_00000001417D1C58[];   // 0x00000001417D1C58
extern void* g_00000001417CAB10[];   // 0x00000001417CAB10

struct Message_0000000141177B00
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    void* f_18;                                     // 0x18
    void* f_20;                                     // 0x20

    __forceinline Message_0000000141177B00(const Message_0000000141177B00& from) : pVtbl(g_00000001417CAB10), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141177B00& from);   // 0x0000000141177B00
};

// non-original: noalias on the functions that get the message; the link saw that none of them keeps its address
struct Message_00000001411BA1C0
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    Message_0000000141177B00* f_18;                 // 0x18
    ProtoString_1413B9650* f_20;                    // 0x20

    __forceinline Message_00000001411BA1C0(const Message_00000001411BA1C0& from) : pVtbl(g_00000001417D1C58), internal_metadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        f_20 = g_0000000141DEAF58;
        f_18 = nullptr;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    __declspec(noalias) ~Message_00000001411BA1C0();   // 0x00000001411B9AC0
    __declspec(noalias) void MergeFrom(const Message_00000001411BA1C0& from);   // 0x00000001411BA1C0
};

// The message as this function builds it.
struct Owner_1411B9AC0
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                          // 0x10
    int nCachedSize;                                // 0x14
    Message_0000000141177B00* f_18;                 // 0x18
    ProtoString_1413B9650* f_20;                    // 0x20

    __forceinline Owner_1411B9AC0() : pVtbl(g_00000001417D1C58), internal_metadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        f_20 = g_0000000141DEAF58;
        *(unsigned long long*)has_bits = 0;   // non-original: with nCachedSize, in one store
        f_18 = nullptr;
    }
    __declspec(noalias) ~Owner_1411B9AC0();   // 0x00000001411B9AC0
    operator const Message_00000001411BA1C0&() const { return *(const Message_00000001411BA1C0*)this; }

    __forceinline void set_20(const String_140035890& tValue)
    {
        has_bits[0] |= 2;
        // non-original: the comparison as a difference, which the compiler folds late, after it kept the store of the empty string
        if ((unsigned long long)f_20 - (unsigned long long)g_0000000141DEAF58 == 0)
            f_20 = new (GetAllocator()) ProtoString_1413B9650();
        if (f_20 != (const ProtoString_1413B9650*)&tValue)
            sub_0000000140069E00((String_140035890*)f_20, tValue.pData, Param2_140069E00{ tValue.nSize });
    }
    __forceinline void set_allocated_18(Message_0000000141177B00* p)
    {
        f_18 = p;
        has_bits[0] = (has_bits[0] & ~1u) | (p != nullptr);
    }
};

struct HashMap_140C0FD50;
void* sub_0000000140C0FD50(const HashMap_140C0FD50* pMap);   // 0x0000000140C0FD50

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_140C2F9F0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Service_140C2F9F0;

void sub_0000000140C2F770(void* p0, void* p1, void* p2);   // 0x0000000140C2F770

struct Owner_140C2F9F0;
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct BoundArgs_140C2F9F0
{
    struct Placeholder {} tFirst;                   // 0x00
    Owner_140C2F9F0* pOwner;                         // 0x08

    BoundArgs_140C2F9F0(Owner_140C2F9F0* p) : pOwner(p) {}
};
struct BoundCallback_140C2F9F0
{
    void (*pfnHandler)(void*, void*, void*);        // 0x00
    BoundArgs_140C2F9F0 tArgs;                       // 0x08

    BoundCallback_140C2F9F0(void (*pfn)(void*, void*, void*), Owner_140C2F9F0* p) : pfnHandler(pfn), tArgs(p) {}
    BoundCallback_140C2F9F0(BoundCallback_140C2F9F0&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct CallbackImpl_140C2F9F0 : FunctionImplBase, BoundCallback_140C2F9F0
{
    CallbackImpl_140C2F9F0(BoundCallback_140C2F9F0&& t) : BoundCallback_140C2F9F0(static_cast<BoundCallback_140C2F9F0&&>(t)) {}
    void Invoke() override;   // 0x00000001400DD520
    void GetTypeInfo() override;   // 0x00000001400DD500
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001400DD4D0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001400DD4D0
    void* GetCallable() override;   // 0x000000014005F300
};

// The callback as the job keeps it.
struct KeptCallback_140C2F9F0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140C2F9F0(const Function_14008F8C0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    KeptCallback_140C2F9F0(const KeptCallback_140C2F9F0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_140C2F9F0()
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

void sub_00000001410EB470(Service_140C2F9F0* pService, const Message_00000001411BA1C0& tMessage, const Function_14008F8C0& tCallback);   // 0x00000001410EB470

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_140C2F9F0
{
    KeptCallback_140C2F9F0 tCallback;   // 0x00

    TupleCallback_140C2F9F0(const Function_14008F8C0& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_140C2F9F0(TupleCallback_140C2F9F0&& t) : tCallback(static_cast<KeptCallback_140C2F9F0&&>(t.tCallback)) {}
};
struct TupleMessage_140C2F9F0 : TupleCallback_140C2F9F0
{
    Message_00000001411BA1C0 tMessage;   // 0x28

    TupleMessage_140C2F9F0(const Message_00000001411BA1C0& tMessage_, const Function_14008F8C0& tCallback_) : TupleCallback_140C2F9F0(tCallback_), tMessage(tMessage_) {}
    TupleMessage_140C2F9F0(TupleMessage_140C2F9F0&& t) : TupleCallback_140C2F9F0(static_cast<TupleCallback_140C2F9F0&&>(t)), tMessage(static_cast<Message_00000001411BA1C0&&>(t.tMessage)) {}
};
struct TupleService_140C2F9F0 : TupleMessage_140C2F9F0
{
    Service_140C2F9F0* pService;   // 0x50

    TupleService_140C2F9F0(Service_140C2F9F0* pService_, const Message_00000001411BA1C0& tMessage_, const Function_14008F8C0& tCallback_) : TupleMessage_140C2F9F0(tMessage_, tCallback_), pService(pService_) {}
    TupleService_140C2F9F0(TupleService_140C2F9F0&& t) : TupleMessage_140C2F9F0(static_cast<TupleMessage_140C2F9F0&&>(t)), pService(t.pService) {}
};

struct Bound_140C2F9F0
{
    decltype(&sub_00000001410EB470) pfn;            // 0x00
    TupleService_140C2F9F0 tArguments;               // 0x08

    Bound_140C2F9F0(decltype(&sub_00000001410EB470) p, Service_140C2F9F0* pService_, const Message_00000001411BA1C0& tMessage_, const Function_14008F8C0& tCallback_)
        : pfn(p), tArguments(pService_, tMessage_, tCallback_) {}
    Bound_140C2F9F0(Bound_140C2F9F0&& t) : pfn(t.pfn), tArguments(static_cast<TupleService_140C2F9F0&&>(t.tArguments)) {}
};

struct FunctionImpl_140C2F9F0
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0x60 / 8];            // 0x08

    FunctionImpl_140C2F9F0(Bound_140C2F9F0&& t);   // 0x00000001410ED080
};

struct Service_140C2F9F0
{
    void* pUnknown00;                               // 0x00
    JobQueue_140C2F9F0* pQueue;                     // 0x08

    __forceinline void Post(const Message_00000001411BA1C0& tMessage, const Function_14008F8C0& tCallback)
    {
        Function_14008F8C0 tJob((FunctionImpl_140C2F9F0*)nullptr, Bound_140C2F9F0(&sub_00000001410EB470, this, tMessage, tCallback));
        JobQueue_140C2F9F0* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Session_140C2F9F0
{
    char aUnknown00[0xC0];
    String_140035890 tName;                         // 0xC0
    char aUnknownD0[0x508040 - 0xD0];
    Message_0000000141177B00 tIdentity;             // at +0x508040
};

struct Owner_140C2F9F0
{
    char aUnknown00[0x18];
    Session_140C2F9F0* pSession;                    // 0x18

    void sub_0000000140C2F9F0();
};

// Sends the session's name and identity through its service, which answers to 0x140C2F770.
// 0x0000000140C2F9F0
void Owner_140C2F9F0::sub_0000000140C2F9F0()
{
    Owner_1411B9AC0 tMessage;
    tMessage.set_20(pSession->tName);
    tMessage.set_allocated_18(new (GetAllocator()) Message_0000000141177B00(pSession->tIdentity));
    Service_140C2F9F0* pService = (Service_140C2F9F0*)sub_0000000140C0FD50((const HashMap_140C0FD50*)pSession);
    pService->Post(tMessage, Function_14008F8C0((CallbackImpl_140C2F9F0*)nullptr, BoundCallback_140C2F9F0(&sub_0000000140C2F770, this)));
}
