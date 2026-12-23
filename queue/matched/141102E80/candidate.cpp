// iblis: std:c++17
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

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001417D2968[];   // 0x00000001417D2968
struct Repeated_141102E80
{
    void* pElements;                                // 0x00
    int nSize;                                      // 0x08
    int nAllocated;                                 // 0x0C
    int nCapacity;                                  // 0x10

    __forceinline Repeated_141102E80() : pElements(nullptr), nSize(0), nAllocated(0), nCapacity(0) {}
};
struct Message_00000001411C3C30
{
    const void* pVtable;                            // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    Repeated_141102E80 f_18;                                // 0x18
    Repeated_141102E80 f_30;                                // 0x30

    __forceinline Message_00000001411C3C30(const Message_00000001411C3C30& t) : pVtable((const char*)g_00000001417D2968), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    void MergeFrom(const Message_00000001411C3C30& from);   // 0x00000001411C3C30
};
struct KeptCallback_141102E80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    KeptCallback_141102E80(Function_14008F8C0&& t) { sub_000000014006B8F0(&nValue, &t.nValue); }
    KeptCallback_141102E80(KeptCallback_141102E80&& t) { sub_000000014006B8F0(&nValue, &t.nValue); }
};
template <int N> struct Placeholder_141102E80 {};
static const Placeholder_141102E80<1> tPlaceholder1{};
static const Placeholder_141102E80<2> tPlaceholder2{};
struct Connections_141102E80
{
    char aUnknown00[0x148];
    struct Connection { char aUnknown00[0x08]; unsigned int nId; }* pConnection;   // 0x148
};
struct Client_141102E80
{
    char aUnknown00[0xB8];
    Connections_141102E80* pConnections;                    // 0xB8
};
struct Owner_141102E80
{
    void* pUnknown00;                               // 0x00
    Client_141102E80* pClient;                              // 0x08

    void sub_0000000141102E80(const Message_00000001411C3C30& tRequest, const struct String_14120A9B0& sTarget, Function_14008F8C0&& tCallback);
};
struct SmallObjectHolder;
void sub_00000001410FB6E0(void* pUnused1, const int* pValue, void* pUnused3, void* pUnused4, SmallObjectHolder* pHolder);   // 0x00000001410FB6E0

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_141102E80
{
    KeptCallback_141102E80 tCallback;   // 0x00

    TupleCallback_141102E80(Function_14008F8C0&& tCallback_) : tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    TupleCallback_141102E80(TupleCallback_141102E80&& t) : tCallback(static_cast<KeptCallback_141102E80&&>(t.tCallback)) {}
};
struct TupleRequest_141102E80 : TupleCallback_141102E80
{
    Message_00000001411C3C30 tRequest;   // 0x28

    TupleRequest_141102E80(const Message_00000001411C3C30& tRequest_, Function_14008F8C0&& tCallback_) : TupleCallback_141102E80(static_cast<Function_14008F8C0&&>(tCallback_)), tRequest(tRequest_) {}
    TupleRequest_141102E80(TupleRequest_141102E80&& t) : TupleCallback_141102E80(static_cast<TupleCallback_141102E80&&>(t)), tRequest(static_cast<Message_00000001411C3C30&&>(t.tRequest)) {}
};
struct TupleFirst_141102E80 : TupleRequest_141102E80
{
    Placeholder_141102E80<1> tFirst;   // 0x78

    TupleFirst_141102E80(const Placeholder_141102E80<1>& tFirst_, const Message_00000001411C3C30& tRequest_, Function_14008F8C0&& tCallback_) : TupleRequest_141102E80(tRequest_, static_cast<Function_14008F8C0&&>(tCallback_)), tFirst(tFirst_) {}
    TupleFirst_141102E80(TupleFirst_141102E80&& t) : TupleRequest_141102E80(static_cast<TupleRequest_141102E80&&>(t)), tFirst(static_cast<Placeholder_141102E80<1>&&>(t.tFirst)) {}
};
struct TupleSecond_141102E80 : TupleFirst_141102E80
{
    Placeholder_141102E80<2> tSecond;   // 0x80

    TupleSecond_141102E80(const Placeholder_141102E80<2>& tSecond_, const Placeholder_141102E80<1>& tFirst_, const Message_00000001411C3C30& tRequest_, Function_14008F8C0&& tCallback_) : TupleFirst_141102E80(tFirst_, tRequest_, static_cast<Function_14008F8C0&&>(tCallback_)), tSecond(tSecond_) {}
    TupleSecond_141102E80(TupleSecond_141102E80&& t) : TupleFirst_141102E80(static_cast<TupleFirst_141102E80&&>(t)), tSecond(static_cast<Placeholder_141102E80<2>&&>(t.tSecond)) {}
};
struct TupleOwner_141102E80 : TupleSecond_141102E80
{
    Owner_141102E80* pOwner;   // 0x88

    TupleOwner_141102E80(Owner_141102E80* pOwner_, const Placeholder_141102E80<2>& tSecond_, const Placeholder_141102E80<1>& tFirst_, const Message_00000001411C3C30& tRequest_, Function_14008F8C0&& tCallback_) : TupleSecond_141102E80(tSecond_, tFirst_, tRequest_, static_cast<Function_14008F8C0&&>(tCallback_)), pOwner(pOwner_) {}
    TupleOwner_141102E80(TupleOwner_141102E80&& t) : TupleSecond_141102E80(static_cast<TupleSecond_141102E80&&>(t)), pOwner(t.pOwner) {}
    ~TupleOwner_141102E80();   // 0x0000000141103020
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct Bound_141102E80
{
    decltype(&sub_00000001410FB6E0) pfn;            // 0x00
    TupleOwner_141102E80 tArguments;               // 0x08

    Bound_141102E80(decltype(&sub_00000001410FB6E0) p, Owner_141102E80* pOwner_, const Placeholder_141102E80<2>& tSecond_, const Placeholder_141102E80<1>& tFirst_, const Message_00000001411C3C30& tRequest_, Function_14008F8C0&& tCallback_)
        : pfn(p), tArguments(pOwner_, tSecond_, tFirst_, tRequest_, static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Bound_141102E80(Bound_141102E80&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_141102E80&&>(t.tArguments)) {}
};

struct FunctionImpl_141102E80 : FunctionImplBase, Bound_141102E80
{
    FunctionImpl_141102E80(Bound_141102E80&& t) : Bound_141102E80(static_cast<Bound_141102E80&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001411034D0
    void Invoke() override;   // 0x0000000141103400
    void GetTypeInfo() override;   // 0x0000000140C6BE30
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001411032C0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001411032D0
    void* GetCallable() override;   // 0x000000014005F300
};

struct IMessage_141230DA0;
struct String_14120A9B0;
struct Payload_1413832F0;
void sub_0000000141230DA0(unsigned int nConnection, const String_14120A9B0& sTarget, const IMessage_141230DA0* pRequest, const Payload_1413832F0& tCallback);   // 0x0000000141230DA0

// Sends the request; a job keeps the owner, the request and the callback for the answer.
// 0x0000000141102E80
void Owner_141102E80::sub_0000000141102E80(const Message_00000001411C3C30& tRequest, const String_14120A9B0& sTarget, Function_14008F8C0&& tCallback)
{
    Function_14008F8C0 tJob((FunctionImpl_141102E80*)nullptr, Bound_141102E80(&sub_00000001410FB6E0, this, tPlaceholder2, tPlaceholder1, tRequest, static_cast<Function_14008F8C0&&>(tCallback)));
    sub_0000000141230DA0(pClient->pConnections->pConnection->nId, sTarget, (const IMessage_141230DA0*)&tRequest, (const Payload_1413832F0&)tJob);
}
