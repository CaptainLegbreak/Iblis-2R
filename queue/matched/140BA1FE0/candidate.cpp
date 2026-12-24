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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005CDB0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    String_000000014005CDB0() {}
    __forceinline String_000000014005CDB0(const String_000000014005CDB0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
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
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_00000001416E2AC0[];   // 0x00000001416E2AC0
extern const char g_00000001416E2860[];   // 0x00000001416E2860
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
struct Message_140498EC0;
// non-original: noalias on the three functions that get the request; the link saw that none of them keeps its address
__declspec(noalias) void sub_0000000140498EC0(Message_140498EC0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140498EC0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pMember);   // 0x00000001406B4820
struct Message_000000014112E820
{
    __declspec(noalias) Message_000000014112E820(const Message_000000014112E820& from);   // 0x000000014112E4E0
};
struct HashMap_140BA5ED0;
void* sub_0000000140BA5ED0(const HashMap_140BA5ED0* pMap);   // 0x0000000140BA5ED0

struct Request_140BA1FE0
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    ProtoString_14132B2C0* f_18;                    // 0x18
    ProtoString_14132B2C0* f_20;                    // 0x20
    int f_28;                                       // 0x28
    int f_2C;                                       // 0x2C

    __forceinline Request_140BA1FE0(const Request_140BA1FE0& t) { ::new ((void*)this) Message_000000014112E820((const Message_000000014112E820&)t); }
};

// The request as this function builds it.
struct Owner_14112E540
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    ProtoString_14132B2C0* f_18;                    // 0x18
    ProtoString_14132B2C0* f_20;                    // 0x20
    int f_28;                                       // 0x28
    int f_2C;                                       // 0x2C

    __forceinline Owner_14112E540() : pVtbl(g_00000001416E2AC0), internal_metadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        *(unsigned long long*)&has_bits = 0;   // non-original: with nCachedSize, in one store
        f_18 = g_0000000141CFBD30;
        f_20 = g_0000000141CFBD30;
        f_28 = 0;
        f_2C = 0;
    }
    __declspec(noalias) ~Owner_14112E540();   // 0x000000014112E540
    operator const Request_140BA1FE0&() const { return *(const Request_140BA1FE0*)this; }
};

// An answer without entries.
struct Answer_140BA1FE0
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    void** elements_;                               // 0x18
    int current_size_;                              // 0x20
    int allocated_size_;                            // 0x24
    int total_size_;                                // 0x28

    __forceinline Answer_140BA1FE0() : pVtbl(g_00000001416E2860), internal_metadata(nullptr), elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0)
    {
        nCachedSize = 0;
        memset((void*)&has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Answer_140BA1FE0()
    {
        pVtbl = g_00000001416E2860;
        sub_00000001406B4820((Array_1406B4820*)&elements_);
        sub_0000000140A02FE0(&internal_metadata);
    }
};

struct AnswerCallback_140BA1FE0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const int& nError, const Answer_140BA1FE0& tAnswer);
};

__forceinline void Call_140BA1FE0(Function_14007FF80& tCallback, int nError, const Answer_140BA1FE0& tAnswer)
{
    ((AnswerCallback_140BA1FE0*)tCallback.Get())->Invoke(nError, tAnswer);
}

// A string as a local: its buffer is an array here.
struct LocalString_140BA1FE0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];

    LocalString_140BA1FE0() : pData(aBuffer), nSize(0), nCapacity(15), bNotOwned(1) { *pData = 0; }
    ~LocalString_140BA1FE0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_140BA1FE0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Service_140BA1FE0;

// The callback as the job keeps it.
struct KeptCallback_140BA1FE0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140BA1FE0(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    KeptCallback_140BA1FE0(KeptCallback_140BA1FE0&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~KeptCallback_140BA1FE0() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: the service, copies of the request and the session's name, and the callback handed over.
struct Object_141077150
{
    Service_140BA1FE0* pOwner;   // 0x00
    Request_140BA1FE0 tRequest;   // 0x08
    String_000000014005CDB0 tName;   // 0x40
    KeptCallback_140BA1FE0 tCallback;   // 0x68

    Object_141077150(Service_140BA1FE0* pOwner_, const Request_140BA1FE0& tRequest_, const String_000000014005CDB0& tName_, Function_14007FF80&& tCallback_)
        : pOwner(pOwner_), tRequest(tRequest_), tName(tName_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Object_141077150(Object_141077150&& t)
        : pOwner(t.pOwner), tRequest(static_cast<Request_140BA1FE0&&>(t.tRequest)), tName(static_cast<String_000000014005CDB0&&>(t.tName)), tCallback(static_cast<KeptCallback_140BA1FE0&&>(t.tCallback)) {}
    ~Object_141077150();   // 0x0000000141077150
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140BA1FE0 : FunctionImplBase, Object_141077150
{
    FunctionImpl_140BA1FE0(Object_141077150&& t) : Object_141077150(static_cast<Object_141077150&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141077F60
    void Invoke() override;   // 0x0000000141077600
    void GetTypeInfo() override;   // 0x00000001410775E0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141077560
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141077570
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Service_140BA1FE0
{
    void* pUnknown00;                               // 0x00
    JobQueue_140BA1FE0* pQueue;                     // 0x08

    __forceinline void Post(const Request_140BA1FE0& tRequest, const String_000000014005CDB0& tName, Function_14007FF80&& tCallback)
    {
        Function_14007FF80 tJob((FunctionImpl_140BA1FE0*)nullptr, Object_141077150(this, tRequest, tName, static_cast<Function_14007FF80&&>(tCallback)));
        JobQueue_140BA1FE0* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

// The id as text.
static __forceinline LocalString_140BA1FE0 Format(unsigned long long nId)
{
    LocalString_140BA1FE0 t;
    sub_0000000140084AD0(&t, "%llu", nId);
    return t;
}

struct Session_140BA1FE0
{
    char aUnknown00[0xC0];
    String_000000014005CDB0 tName;                  // 0xC0
};

struct Owner_140BA1FE0
{
    char aUnknown00000[0x2F058];
    Session_140BA1FE0* pSession;                // 0x2F058

    void sub_0000000140BA1FE0(const ProtoString_14132B2C0& tText, unsigned long long nId, Function_14007FF80&& tCallback);
};

// Queues a request that holds the text and the id on the session's service; without a session the callback gets error 1
// and an empty answer at once.
// 0x0000000140BA1FE0
void Owner_140BA1FE0::sub_0000000140BA1FE0(const ProtoString_14132B2C0& tText, unsigned long long nId, Function_14007FF80&& tCallback)
{
    if (pSession != nullptr)
    {
        Owner_14112E540 tRequest;
        const LocalString_140BA1FE0& tId = Format(nId);
        *(unsigned int*)&tRequest.has_bits |= 2;
        if (tRequest.f_20 == g_0000000141CFBD30)
            tRequest.f_20 = new (GetAllocator()) ProtoString_14132B2C0();
        if (tRequest.f_20 != (ProtoString_14132B2C0*)&tId)
            sub_00000001400648B0((String_1400357E0*)tRequest.f_20, tId.pData, Param2_1400648B0{ tId.nSize });
        sub_0000000140498EC0((Message_140498EC0*)&tRequest, &tText);
        *(unsigned int*)&tRequest.has_bits |= 4;
        tRequest.f_28 = 1;
        *(unsigned int*)&tRequest.has_bits |= 8;
        tRequest.f_2C = 1;
        Session_140BA1FE0* pSession = this->pSession;
        Service_140BA1FE0* pService = (Service_140BA1FE0*)sub_0000000140BA5ED0((const HashMap_140BA5ED0*)pSession);
        pService->Post(tRequest, pSession->tName, static_cast<Function_14007FF80&&>(tCallback));
    }
    else
    {
        Call_140BA1FE0(tCallback, 1, Answer_140BA1FE0());
    }
}
