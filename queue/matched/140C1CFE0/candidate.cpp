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
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005CDA0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20

    String_000000014005CDA0() {}
    __forceinline String_000000014005CDA0(const String_000000014005CDA0& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
};

struct ProtoString_1413B9650;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CFD20[];   // 0x00000001417CFD20
extern const char g_00000001417D00B0[];   // 0x00000001417D00B0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
struct Message_1404E5600;
void sub_00000001404E5600(Message_1404E5600* pThis, const ProtoString_1413B9650* pValue);   // 0x00000001404E5600
struct RepeatedPtrField_140690780;
ProtoString_1413B9650* sub_0000000140690780(RepeatedPtrField_140690780* pField);   // 0x0000000140690780
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pMember);   // 0x0000000140724520
struct sub_00000001411B3370_Msg;
sub_00000001411B3370_Msg* sub_00000001411B3370(sub_00000001411B3370_Msg* m, const sub_00000001411B3370_Msg* pFrom);   // 0x00000001411B3370
struct HashMap_140C20BA0;
void* sub_0000000140C20BA0(const HashMap_140C20BA0* pMap);   // 0x0000000140C20BA0

struct Request_140C1CFE0
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    ProtoString_1413B9650* f_18;                    // 0x18
    void** elements_;                               // 0x20
    int current_size_;                              // 0x28
    int allocated_size_;                            // 0x2C
    int total_size_;                                // 0x30

    __forceinline Request_140C1CFE0(const Request_140C1CFE0& t) { sub_00000001411B3370((sub_00000001411B3370_Msg*)this, (const sub_00000001411B3370_Msg*)&t); }
};

// The request as this function builds it.
struct Owner_1411B33E0
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    ProtoString_1413B9650* f_18;                    // 0x18
    void** elements_;                               // 0x20
    int current_size_;                              // 0x28
    int allocated_size_;                            // 0x2C
    int total_size_;                                // 0x30

    __forceinline Owner_1411B33E0() : pVtbl((void* const*)g_00000001417CFD20), internal_metadata(nullptr), elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        f_18 = g_0000000141DEAF58;
        memset(has_bits, 0, sizeof(has_bits));
    }
    ~Owner_1411B33E0();   // 0x00000001411B33E0
    operator const Request_140C1CFE0&() const { return *(const Request_140C1CFE0*)this; }
};

// An answer without entries.
struct Answer_140C1CFE0
{
    const void* pVtbl;                              // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    void** elements_;                               // 0x18
    int current_size_;                              // 0x20
    int allocated_size_;                            // 0x24
    int total_size_;                                // 0x28

    __forceinline Answer_140C1CFE0() : pVtbl(g_00000001417D00B0), internal_metadata(nullptr), elements_(nullptr), current_size_(0), allocated_size_(0), total_size_(0)
    {
        nCachedSize = 0;
        memset((void*)&has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Answer_140C1CFE0()
    {
        pVtbl = g_00000001417D00B0;
        sub_0000000140724520((Array_140724520*)&elements_);
        sub_0000000140A7CCF0(&internal_metadata);
    }
};

struct AnswerCallback_140C1CFE0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const int& nError, const Answer_140C1CFE0& tAnswer);
};

__forceinline void Call_140C1CFE0(Function_14008F8C0& tCallback, int nError, const Answer_140C1CFE0& tAnswer)
{
    ((AnswerCallback_140C1CFE0*)tCallback.Get())->Invoke(nError, tAnswer);
}

// A string as a local: its buffer is an array here.
struct LocalString_140C1CFE0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];

    LocalString_140C1CFE0() : pData(aBuffer), nSize(0), nCapacity(15), bNotOwned(1) { *pData = 0; }
    ~LocalString_140C1CFE0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_140C1CFE0
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Service_140C1CFE0;

// The callback as the job keeps it.
struct KeptCallback_140C1CFE0
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140C1CFE0(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    KeptCallback_140C1CFE0(KeptCallback_140C1CFE0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~KeptCallback_140C1CFE0() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: the service, copies of the request and the session's name, and the callback handed over.
struct Object_1410FB660
{
    Service_140C1CFE0* pOwner;   // 0x00
    Request_140C1CFE0 tRequest;   // 0x08
    String_000000014005CDA0 tName;   // 0x40
    KeptCallback_140C1CFE0 tCallback;   // 0x68

    Object_1410FB660(Service_140C1CFE0* pOwner_, const Request_140C1CFE0& tRequest_, const String_000000014005CDA0& tName_, Function_14008F8C0&& tCallback_)
        : pOwner(pOwner_), tRequest(tRequest_), tName(tName_), tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Object_1410FB660(Object_1410FB660&& t)
        : pOwner(t.pOwner), tRequest(static_cast<Request_140C1CFE0&&>(t.tRequest)), tName(static_cast<String_000000014005CDA0&&>(t.tName)), tCallback(static_cast<KeptCallback_140C1CFE0&&>(t.tCallback)) {}
    ~Object_1410FB660();   // 0x00000001410FB660
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140C1CFE0 : FunctionImplBase, Object_1410FB660
{
    FunctionImpl_140C1CFE0(Object_1410FB660&& t) : Object_1410FB660(static_cast<Object_1410FB660&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410FC510
    void Invoke() override;   // 0x00000001410FB7A0
    void GetTypeInfo() override;   // 0x0000000140C6BE30
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410FB720
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410FB730
    void* GetCallable() override;   // 0x000000014005F300
};

struct Service_140C1CFE0
{
    void* pUnknown00;                               // 0x00
    JobQueue_140C1CFE0* pQueue;                     // 0x08

    __forceinline void Post(const Request_140C1CFE0& tRequest, const String_000000014005CDA0& tName, Function_14008F8C0&& tCallback)
    {
        Function_14008F8C0 tJob((FunctionImpl_140C1CFE0*)nullptr, Object_1410FB660(this, tRequest, tName, static_cast<Function_14008F8C0&&>(tCallback)));
        JobQueue_140C1CFE0* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

// The id as text.
static __forceinline LocalString_140C1CFE0 Format(unsigned long long nId)
{
    LocalString_140C1CFE0 t;
    sub_000000014005EDE0(&t, "%llu", nId);
    return t;
}

struct Session_140C1CFE0
{
    char aUnknown00[0xC0];
    String_000000014005CDA0 tName;                  // 0xC0
};

struct Owner_140C1CFE0
{
    char aUnknown00000[0x2F058];
    Session_140C1CFE0* pSession;                // 0x2F058

    void sub_0000000140C1CFE0(const ProtoString_1413B9650& tText, unsigned long long nId, Function_14008F8C0&& tCallback);
};

// Queues a request that holds the text and the id on the session's service; without a session the callback gets error 1
// and an empty answer at once.
// 0x0000000140C1CFE0
void Owner_140C1CFE0::sub_0000000140C1CFE0(const ProtoString_1413B9650& tText, unsigned long long nId, Function_14008F8C0&& tCallback)
{
    if (pSession != nullptr)
    {
        Owner_1411B33E0 tRequest;
        const LocalString_140C1CFE0& tId = Format(nId);
        sub_00000001404E5600((Message_1404E5600*)&tRequest, &tText);
        ProtoString_1413B9650* pEntry = sub_0000000140690780((RepeatedPtrField_140690780*)&tRequest.elements_);
        if (pEntry != (ProtoString_1413B9650*)&tId)
            sub_0000000140069E00((String_140035890*)pEntry, tId.pData, Param2_140069E00{ tId.nSize });
        Session_140C1CFE0* pSession = this->pSession;
        Service_140C1CFE0* pService = (Service_140C1CFE0*)sub_0000000140C20BA0((const HashMap_140C20BA0*)pSession);
        pService->Post(tRequest, pSession->tName, static_cast<Function_14008F8C0&&>(tCallback));
    }
    else
    {
        Call_140C1CFE0(tCallback, 1, Answer_140C1CFE0());
    }
}
