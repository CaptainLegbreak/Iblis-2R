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
struct String_1400357E0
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

// Takes the memory from the game's allocator.
inline void* operator new(unsigned long long nSize, IAllocator* pAllocator) noexcept { return pAllocator->Allocate(nSize, 0x10); }

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
extern void* g_00000001416E4668[];   // 0x00000001416E4668
extern void* g_00000001416DD5B8[];   // 0x00000001416DD5B8

struct Message_00000001410F3650
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    void* f_18;                                     // 0x18
    void* f_20;                                     // 0x20

    __forceinline Message_00000001410F3650(const Message_00000001410F3650& from) : pVtbl(g_00000001416DD5B8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F3650& from);   // 0x00000001410F3650
};

// non-original: noalias on the functions that get the message; the link saw that none of them keeps its address
struct Message_0000000141135B00
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    Message_00000001410F3650* f_18;                 // 0x18
    ProtoString_14132B2C0* f_20;                    // 0x20

    __forceinline Message_0000000141135B00(const Message_0000000141135B00& from) : pVtbl(g_00000001416E4668), internal_metadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        f_20 = g_0000000141CFBD30;
        f_18 = nullptr;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    __declspec(noalias) ~Message_0000000141135B00();   // 0x0000000141135400
    __declspec(noalias) void MergeFrom(const Message_0000000141135B00& from);   // 0x0000000141135B00
};

// The message as this function builds it.
struct Owner_141135400
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                          // 0x10
    int nCachedSize;                                // 0x14
    Message_00000001410F3650* f_18;                 // 0x18
    ProtoString_14132B2C0* f_20;                    // 0x20

    __forceinline Owner_141135400() : pVtbl(g_00000001416E4668), internal_metadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        f_20 = g_0000000141CFBD30;
        *(unsigned long long*)has_bits = 0;   // non-original: with nCachedSize, in one store
        f_18 = nullptr;
    }
    __declspec(noalias) ~Owner_141135400();   // 0x0000000141135400
    operator const Message_0000000141135B00&() const { return *(const Message_0000000141135B00*)this; }

    __forceinline void set_20(const String_1400357E0& tValue)
    {
        has_bits[0] |= 2;
        // non-original: the comparison as a difference, which the compiler folds late, after it kept the store of the empty string
        if ((unsigned long long)f_20 - (unsigned long long)g_0000000141CFBD30 == 0)
            f_20 = new (GetAllocator()) ProtoString_14132B2C0();
        if (f_20 != (const ProtoString_14132B2C0*)&tValue)
            sub_00000001400648B0((String_1400357E0*)f_20, tValue.pData, Param2_1400648B0{ tValue.nSize });
    }
    __forceinline void set_allocated_18(Message_00000001410F3650* p)
    {
        f_18 = p;
        has_bits[0] = (has_bits[0] & ~1u) | (p != nullptr);
    }
};

struct HashMap_140B95090;
void* sub_0000000140B95090(const HashMap_140B95090* pMap);   // 0x0000000140B95090

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_140BB4A90
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Service_140BB4A90;

void sub_0000000140BB4810(void* p0, void* p1, void* p2);   // 0x0000000140BB4810

struct Owner_140BB4A90;
// The placeholders of the callback's arguments and the owner, in the order std::tuple stores them.
struct BoundArgs_140BB4A90
{
    struct Placeholder {} tFirst;                   // 0x00
    Owner_140BB4A90* pOwner;                         // 0x08

    BoundArgs_140BB4A90(Owner_140BB4A90* p) : pOwner(p) {}
};
struct BoundCallback_140BB4A90
{
    void (*pfnHandler)(void*, void*, void*);        // 0x00
    BoundArgs_140BB4A90 tArgs;                       // 0x08

    BoundCallback_140BB4A90(void (*pfn)(void*, void*, void*), Owner_140BB4A90* p) : pfnHandler(pfn), tArgs(p) {}
    BoundCallback_140BB4A90(BoundCallback_140BB4A90&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};
struct CallbackImpl_140BB4A90 : FunctionImplBase, BoundCallback_140BB4A90
{
    CallbackImpl_140BB4A90(BoundCallback_140BB4A90&& t) : BoundCallback_140BB4A90(static_cast<BoundCallback_140BB4A90&&>(t)) {}
    void Invoke() override;   // 0x00000001400C5D10
    void GetTypeInfo() override;   // 0x00000001400C5CF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001400C5CC0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001400C5CC0
    void* GetCallable() override;   // 0x000000014005F0E0
};

// The callback as the job keeps it.
struct KeptCallback_140BB4A90
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140BB4A90(const Function_14007FF80& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    KeptCallback_140BB4A90(const KeptCallback_140BB4A90& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_140BB4A90()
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

void sub_00000001410671A0(Service_140BB4A90* pService, const Message_0000000141135B00& tMessage, const Function_14007FF80& tCallback);   // 0x00000001410671A0

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_140BB4A90
{
    KeptCallback_140BB4A90 tCallback;   // 0x00

    TupleCallback_140BB4A90(const Function_14007FF80& tCallback_) : tCallback(tCallback_) {}
    TupleCallback_140BB4A90(TupleCallback_140BB4A90&& t) : tCallback(static_cast<KeptCallback_140BB4A90&&>(t.tCallback)) {}
};
struct TupleMessage_140BB4A90 : TupleCallback_140BB4A90
{
    Message_0000000141135B00 tMessage;   // 0x28

    TupleMessage_140BB4A90(const Message_0000000141135B00& tMessage_, const Function_14007FF80& tCallback_) : TupleCallback_140BB4A90(tCallback_), tMessage(tMessage_) {}
    TupleMessage_140BB4A90(TupleMessage_140BB4A90&& t) : TupleCallback_140BB4A90(static_cast<TupleCallback_140BB4A90&&>(t)), tMessage(static_cast<Message_0000000141135B00&&>(t.tMessage)) {}
};
struct TupleService_140BB4A90 : TupleMessage_140BB4A90
{
    Service_140BB4A90* pService;   // 0x50

    TupleService_140BB4A90(Service_140BB4A90* pService_, const Message_0000000141135B00& tMessage_, const Function_14007FF80& tCallback_) : TupleMessage_140BB4A90(tMessage_, tCallback_), pService(pService_) {}
    TupleService_140BB4A90(TupleService_140BB4A90&& t) : TupleMessage_140BB4A90(static_cast<TupleMessage_140BB4A90&&>(t)), pService(t.pService) {}
};

struct Bound_140BB4A90
{
    decltype(&sub_00000001410671A0) pfn;            // 0x00
    TupleService_140BB4A90 tArguments;               // 0x08

    Bound_140BB4A90(decltype(&sub_00000001410671A0) p, Service_140BB4A90* pService_, const Message_0000000141135B00& tMessage_, const Function_14007FF80& tCallback_)
        : pfn(p), tArguments(pService_, tMessage_, tCallback_) {}
    Bound_140BB4A90(Bound_140BB4A90&& t) : pfn(t.pfn), tArguments(static_cast<TupleService_140BB4A90&&>(t.tArguments)) {}
};

struct FunctionImpl_140BB4A90
{
    void* pVtbl;                                    // 0x00
    unsigned long long aBound[0x60 / 8];            // 0x08

    FunctionImpl_140BB4A90(Bound_140BB4A90&& t);   // 0x0000000141068DA0
};

struct Service_140BB4A90
{
    void* pUnknown00;                               // 0x00
    JobQueue_140BB4A90* pQueue;                     // 0x08

    __forceinline void Post(const Message_0000000141135B00& tMessage, const Function_14007FF80& tCallback)
    {
        Function_14007FF80 tJob((FunctionImpl_140BB4A90*)nullptr, Bound_140BB4A90(&sub_00000001410671A0, this, tMessage, tCallback));
        JobQueue_140BB4A90* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Session_140BB4A90
{
    char aUnknown00[0xC0];
    String_1400357E0 tName;                         // 0xC0
    char aUnknownD0[0x508040 - 0xD0];
    Message_00000001410F3650 tIdentity;             // at +0x508040
};

struct Owner_140BB4A90
{
    char aUnknown00[0x18];
    Session_140BB4A90* pSession;                    // 0x18

    void sub_0000000140BB4A90();
};

// Sends the session's name and identity through its service, which answers to 0x140BB4810.
// 0x0000000140BB4A90
void Owner_140BB4A90::sub_0000000140BB4A90()
{
    Owner_141135400 tMessage;
    tMessage.set_20(pSession->tName);
    tMessage.set_allocated_18(new (GetAllocator()) Message_00000001410F3650(pSession->tIdentity));
    Service_140BB4A90* pService = (Service_140BB4A90*)sub_0000000140B95090((const HashMap_140B95090*)pSession);
    pService->Post(tMessage, Function_14007FF80((CallbackImpl_140BB4A90*)nullptr, BoundCallback_140BB4A90(&sub_0000000140BB4810, this)));
}
