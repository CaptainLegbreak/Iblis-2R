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

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001416E5410[];   // 0x00000001416E5410
struct Repeated_14107EAC0
{
    void* pElements;                                // 0x00
    int nSize;                                      // 0x08
    int nAllocated;                                 // 0x0C
    int nCapacity;                                  // 0x10

    __forceinline Repeated_14107EAC0() : pElements(nullptr), nSize(0), nAllocated(0), nCapacity(0) {}
};
struct Message_000000014113F570
{
    const void* pVtable;                            // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    Repeated_14107EAC0 f_18;                                // 0x18
    Repeated_14107EAC0 f_30;                                // 0x30

    __forceinline Message_000000014113F570(const Message_000000014113F570& t) : pVtable((const char*)g_00000001416E5410), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    void MergeFrom(const Message_000000014113F570& from);   // 0x000000014113F570
};
struct KeptCallback_14107EAC0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    KeptCallback_14107EAC0(Function_14007FF80&& t) { sub_00000001400660D0(&nValue, &t.nValue); }
    KeptCallback_14107EAC0(KeptCallback_14107EAC0&& t) { sub_00000001400660D0(&nValue, &t.nValue); }
};
template <int N> struct Placeholder_14107EAC0 {};
static const Placeholder_14107EAC0<1> tPlaceholder1{};
static const Placeholder_14107EAC0<2> tPlaceholder2{};
struct Connections_14107EAC0
{
    char aUnknown00[0x148];
    struct Connection { char aUnknown00[0x08]; unsigned int nId; }* pConnection;   // 0x148
};
struct Client_14107EAC0
{
    char aUnknown00[0xB8];
    Connections_14107EAC0* pConnections;                    // 0xB8
};
struct Owner_14107EAC0
{
    void* pUnknown00;                               // 0x00
    Client_14107EAC0* pClient;                              // 0x08

    void sub_000000014107EAC0(const Message_000000014113F570& tRequest, const struct String_141186170& sTarget, Function_14007FF80&& tCallback);
};
struct SmallObjectHolder;
void sub_0000000141077240(void* pUnused1, const int* pValue, void* pUnused3, void* pUnused4, SmallObjectHolder* pHolder);   // 0x0000000141077240

// What the job calls its function with, kept as std::tuple keeps it: each element in the class derived from the rest,
// so the last argument comes first.
struct TupleCallback_14107EAC0
{
    KeptCallback_14107EAC0 tCallback;   // 0x00

    TupleCallback_14107EAC0(Function_14007FF80&& tCallback_) : tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    TupleCallback_14107EAC0(TupleCallback_14107EAC0&& t) : tCallback(static_cast<KeptCallback_14107EAC0&&>(t.tCallback)) {}
};
struct TupleRequest_14107EAC0 : TupleCallback_14107EAC0
{
    Message_000000014113F570 tRequest;   // 0x28

    TupleRequest_14107EAC0(const Message_000000014113F570& tRequest_, Function_14007FF80&& tCallback_) : TupleCallback_14107EAC0(static_cast<Function_14007FF80&&>(tCallback_)), tRequest(tRequest_) {}
    TupleRequest_14107EAC0(TupleRequest_14107EAC0&& t) : TupleCallback_14107EAC0(static_cast<TupleCallback_14107EAC0&&>(t)), tRequest(static_cast<Message_000000014113F570&&>(t.tRequest)) {}
};
struct TupleFirst_14107EAC0 : TupleRequest_14107EAC0
{
    Placeholder_14107EAC0<1> tFirst;   // 0x78

    TupleFirst_14107EAC0(const Placeholder_14107EAC0<1>& tFirst_, const Message_000000014113F570& tRequest_, Function_14007FF80&& tCallback_) : TupleRequest_14107EAC0(tRequest_, static_cast<Function_14007FF80&&>(tCallback_)), tFirst(tFirst_) {}
    TupleFirst_14107EAC0(TupleFirst_14107EAC0&& t) : TupleRequest_14107EAC0(static_cast<TupleRequest_14107EAC0&&>(t)), tFirst(static_cast<Placeholder_14107EAC0<1>&&>(t.tFirst)) {}
};
struct TupleSecond_14107EAC0 : TupleFirst_14107EAC0
{
    Placeholder_14107EAC0<2> tSecond;   // 0x80

    TupleSecond_14107EAC0(const Placeholder_14107EAC0<2>& tSecond_, const Placeholder_14107EAC0<1>& tFirst_, const Message_000000014113F570& tRequest_, Function_14007FF80&& tCallback_) : TupleFirst_14107EAC0(tFirst_, tRequest_, static_cast<Function_14007FF80&&>(tCallback_)), tSecond(tSecond_) {}
    TupleSecond_14107EAC0(TupleSecond_14107EAC0&& t) : TupleFirst_14107EAC0(static_cast<TupleFirst_14107EAC0&&>(t)), tSecond(static_cast<Placeholder_14107EAC0<2>&&>(t.tSecond)) {}
};
struct TupleOwner_14107EAC0 : TupleSecond_14107EAC0
{
    Owner_14107EAC0* pOwner;   // 0x88

    TupleOwner_14107EAC0(Owner_14107EAC0* pOwner_, const Placeholder_14107EAC0<2>& tSecond_, const Placeholder_14107EAC0<1>& tFirst_, const Message_000000014113F570& tRequest_, Function_14007FF80&& tCallback_) : TupleSecond_14107EAC0(tSecond_, tFirst_, tRequest_, static_cast<Function_14007FF80&&>(tCallback_)), pOwner(pOwner_) {}
    TupleOwner_14107EAC0(TupleOwner_14107EAC0&& t) : TupleSecond_14107EAC0(static_cast<TupleSecond_14107EAC0&&>(t)), pOwner(t.pOwner) {}
    ~TupleOwner_14107EAC0();   // 0x000000014107EC60
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct Bound_14107EAC0
{
    decltype(&sub_0000000141077240) pfn;            // 0x00
    TupleOwner_14107EAC0 tArguments;               // 0x08

    Bound_14107EAC0(decltype(&sub_0000000141077240) p, Owner_14107EAC0* pOwner_, const Placeholder_14107EAC0<2>& tSecond_, const Placeholder_14107EAC0<1>& tFirst_, const Message_000000014113F570& tRequest_, Function_14007FF80&& tCallback_)
        : pfn(p), tArguments(pOwner_, tSecond_, tFirst_, tRequest_, static_cast<Function_14007FF80&&>(tCallback_)) {}
    Bound_14107EAC0(Bound_14107EAC0&& t) : pfn(t.pfn), tArguments(static_cast<TupleOwner_14107EAC0&&>(t.tArguments)) {}
};

struct FunctionImpl_14107EAC0 : FunctionImplBase, Bound_14107EAC0
{
    FunctionImpl_14107EAC0(Bound_14107EAC0&& t) : Bound_14107EAC0(static_cast<Bound_14107EAC0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014107F110
    void Invoke() override;   // 0x000000014107F040
    void GetTypeInfo() override;   // 0x0000000140BF09E0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014107EF00
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014107EF10
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct IMessage_1411AC530;
struct String_141186170;
struct Payload_1412F4B00;
void sub_00000001411AC530(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411AC530* pRequest, const Payload_1412F4B00& tCallback);   // 0x00000001411AC530

// Sends the request; a job keeps the owner, the request and the callback for the answer.
// 0x000000014107EAC0
void Owner_14107EAC0::sub_000000014107EAC0(const Message_000000014113F570& tRequest, const String_141186170& sTarget, Function_14007FF80&& tCallback)
{
    Function_14007FF80 tJob((FunctionImpl_14107EAC0*)nullptr, Bound_14107EAC0(&sub_0000000141077240, this, tPlaceholder2, tPlaceholder1, tRequest, static_cast<Function_14007FF80&&>(tCallback)));
    sub_00000001411AC530(pClient->pConnections->pConnection->nId, sTarget, (const IMessage_1411AC530*)&tRequest, (const Payload_1412F4B00&)tJob);
}
