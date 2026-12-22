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

// The same base for a callable with arguments: a class of its own, so the compiler doesn't know that the two tables are one.
struct CallbackImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual CallbackImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual CallbackImplBase* MoveTo(FunctionStorage& tWhere) = 0;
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

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Message_0000000141175800
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C

    __forceinline Message_0000000141175800(const Message_0000000141175800& from) : pVtbl(g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long nCount, long* pPrevious);

// The message as this function holds it.
struct Local_140C43270
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18

    __forceinline Local_140C43270() : pVtbl((void**)g_00000001417CBD98), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Local_140C43270()
    {
        pVtbl = (void**)g_00000001417CBD98;
        sub_0000000140A7CCF0(&internal_metadata);
    }
    operator const Message_0000000141175800&() const { return *(const Message_0000000141175800*)this; }
};

struct Text_140C43270
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08

    __forceinline Text_140C43270(const Text_140C43270& t) : pData(t.pData), nSize(t.nSize) {}
};

struct String_000000014005D060
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18

    __forceinline String_000000014005D060(const Text_140C43270& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    String_000000014005D060(String_000000014005D060&& tOther);   // 0x000000014005D060
};

// Counts readers; the semaphore is held while there are any.
struct Lock_140C44300
{
    _RTL_SRWLOCK tMutex;                            // 0x00
    unsigned long long nReaders;                    // 0x08
    void* hSemaphore;                               // 0x10

    __forceinline void UnlockReader()
    {
        AcquireSRWLockExclusive(&tMutex);
        if (--nReaders == 0)
            ReleaseSemaphore(hSemaphore, 1, nullptr);
        ReleaseSRWLockExclusive(&tMutex);
    }
    __forceinline void UnlockWriter() { ReleaseSemaphore(hSemaphore, 1, nullptr); }
};
struct Held_140C44300
{
    Lock_140C44300* pLock;                          // 0x00
    bool bOwned;                                    // 0x08

    __forceinline Held_140C44300() : pLock(nullptr), bOwned(false) {}
};
struct Guard_140C44300
{
    Held_140C44300 tReader;                         // 0x00
    Held_140C44300 tWriter;                         // 0x10
    int nKind;                                      // 0x20
    int nMode;                                      // 0x24
    bool bFlag28;                                   // 0x28

    __forceinline Guard_140C44300(int nKind_) : nKind(nKind_), nMode(2), bFlag28(false) {}
    __forceinline ~Guard_140C44300()
    {
        if (tWriter.bOwned)
            tWriter.pLock->UnlockWriter();
        if (tReader.bOwned)
            tReader.pLock->UnlockReader();
    }
};

struct Array_140C0A610;
void sub_0000000140C0A610(Array_140C0A610* pArray);   // 0x0000000140C0A610
struct Info_140C46460;
struct Result_140C46460;
struct Infos_140C43270
{
    Info_140C46460* pData;                          // 0x00
    unsigned long long nCount;                      // 0x08
    long long nCapacity;                            // 0x10

    __forceinline Infos_140C43270() : pData(nullptr), nCount(0), nCapacity(0) {}
    __forceinline ~Infos_140C43270() { sub_0000000140C0A610((Array_140C0A610*)this); }
};

struct Owner_140C46460;
bool sub_0000000140C46460(Owner_140C46460* pThis, Info_140C46460* pInfo, Result_140C46460* pResult, void* pContext);   // 0x0000000140C46460
struct Catalog_140C43270
{
    void sub_0000000140C490F0(const Text_140C43270& tName, Infos_140C43270& tOut);   // 0x0000000140C490F0
    bool sub_0000000140C46540(const Text_140C43270& tName, Local_140C43270& tOut);   // 0x0000000140C46540
    void sub_0000000140C46E30(const Local_140C43270& tMessage, bool bFlag, Guard_140C44300& tGuard);   // 0x0000000140C46E30
};
struct Store_140C43270
{
    char aUnknown00[0xF0];
    Catalog_140C43270 tCatalog;                      // 0xF0
};
struct HashMap_140C19B30;
void* sub_0000000140C19B30(const HashMap_140C19B30* pMap);   // 0x0000000140C19B30

struct Names_140C43270
{
    bool sub_0000000140C55160(const Text_140C43270& tName);   // 0x0000000140C55160
};
struct Client_140C43270
{
    char aUnknown000000[0x5089B0];
    Names_140C43270 tNames;                          // at +0x5089B0
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct ResultCallback_140C43270
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const int& nError, const Text_140C43270& tName);
};
__forceinline void Call_140C43270(Function_14008F8C0& tCallback, int nError, const Text_140C43270& tName)
{
    ((ResultCallback_140C43270*)tCallback.Get())->Invoke(nError, tName);
}

struct Service_140C43270;
struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_140C43270
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140C43270
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140C43270(const Function_14008F8C0& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    KeptCallback_140C43270(const KeptCallback_140C43270& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~KeptCallback_140C43270() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// The callback as the answer keeps it.
struct MovedCallback_140C43270
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    MovedCallback_140C43270(Function_14008F8C0&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    MovedCallback_140C43270(MovedCallback_140C43270&& tOther) { sub_000000014006B8F0(&nValue, &tOther.nValue); }
    ~MovedCallback_140C43270() { ((Function_14008F8C0*)this)->~Function_14008F8C0(); }
};

// What the job keeps: its owner, a copy of the message and the callback.
struct Object_1410E8720
{
    Service_140C43270* pOwner;   // 0x00
    Message_0000000141175800 tMessage;   // 0x08
    KeptCallback_140C43270 tCallback;   // 0x28

    Object_1410E8720(Service_140C43270* pOwner_, const Message_0000000141175800& tMessage_, const Function_14008F8C0& tCallback_)
        : pOwner(pOwner_), tMessage(tMessage_), tCallback(tCallback_) {}
    Object_1410E8720(Object_1410E8720&& t)
        : pOwner(t.pOwner), tMessage(static_cast<Message_0000000141175800&&>(t.tMessage)), tCallback(static_cast<KeptCallback_140C43270&&>(t.tCallback)) {}
    ~Object_1410E8720();   // 0x00000001410E8720
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140C43270 : FunctionImplBase, Object_1410E8720
{
    FunctionImpl_140C43270(Object_1410E8720&& t) : Object_1410E8720(static_cast<Object_1410E8720&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001410E8F70
    void Invoke() override;   // 0x00000001410F9B60
    void GetTypeInfo() override;   // 0x0000000140C10600
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410F9AD0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410F9AE0
    void* GetCallable() override;   // 0x000000014005F300
};

// What the answer keeps: the name and the callback handed over.
struct Answered_140C43270
{
    String_000000014005D060 tName;   // 0x00
    MovedCallback_140C43270 tCallback;   // 0x28

    Answered_140C43270(const Text_140C43270& tName_, Function_14008F8C0&& tCallback_)
        : tName(tName_), tCallback(static_cast<Function_14008F8C0&&>(tCallback_)) {}
    Answered_140C43270(Answered_140C43270&& t)
        : tName(static_cast<String_000000014005D060&&>(t.tName)), tCallback(static_cast<MovedCallback_140C43270&&>(t.tCallback)) {}
    ~Answered_140C43270();   // 0x0000000140C436F0
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct AnsweredImpl_140C43270 : CallbackImplBase, Answered_140C43270
{
    AnsweredImpl_140C43270(Answered_140C43270&& t) : Answered_140C43270(static_cast<Answered_140C43270&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140C44290
    void Invoke() override;   // 0x0000000140C44230
    void GetTypeInfo() override;   // 0x0000000140C10600
    CallbackImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C44170
    CallbackImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C441D0
    void* GetCallable() override;   // 0x000000014005F300
};

static __forceinline Function_14008F8C0 Wrap_140C43270(Answered_140C43270 tKept)
{
    return Function_14008F8C0((AnsweredImpl_140C43270*)nullptr, static_cast<Answered_140C43270&&>(tKept));
}
struct Service_140C43270
{
    void* pUnknown00;                               // 0x00
    JobQueue_140C43270* pQueue;                     // 0x08
    char aUnknown10[0x70 - 0x10];
    bool bReady;                                    // 0x70

    __forceinline void Post(const Message_0000000141175800& tMessage, const Function_14008F8C0& tCallback)
    {
        Function_14008F8C0 tJob((FunctionImpl_140C43270*)nullptr, Object_1410E8720(this, tMessage, tCallback));
        JobQueue_140C43270* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140C43270
{
    Store_140C43270* pStore;                    // 0x00

    void sub_0000000140C43270(const Text_140C43270& tName, bool bLocal, Function_14008F8C0&& tCallback);
};

// Looks the name up in the store's catalog. A hit that is known by name, or that the caller wants handled here, is
// taken over at once and the callback told so; any other hit is queued on the service, which answers the callback.
// 0x0000000140C43270
void Owner_140C43270::sub_0000000140C43270(const Text_140C43270& tName, bool bLocal, Function_14008F8C0&& tCallback)
{
    if (pStore == nullptr)
        return;
    Local_140C43270 tMessage;
    Infos_140C43270 tInfos;
    pStore->tCatalog.sub_0000000140C490F0(tName, tInfos);
    if (tInfos.nCount == 1)
    {
        Guard_140C44300 tGuard(0);
        sub_0000000140C46460((Owner_140C46460*)&pStore->tCatalog, tInfos.pData, (Result_140C46460*)&tMessage, &tGuard);
    }
    else if (tInfos.nCount == 0)
    {
        Text_140C43270 tCopy = tName;
        pStore->tCatalog.sub_0000000140C46540(tCopy, tMessage);
    }
    if (tMessage.has_bits[0] & 1)
    {
        if (((Client_140C43270*)sub_0000000140C062C0())->tNames.sub_0000000140C55160(tName) || bLocal)
        {
            {
                Guard_140C44300 tGuard(1);
                pStore->tCatalog.sub_0000000140C46E30(tMessage, true, tGuard);
            }
            Call_140C43270(tCallback, 0, tName);
        }
        else
        {
            Service_140C43270* pService = (Service_140C43270*)sub_0000000140C19B30((const HashMap_140C19B30*)pStore);
            if (pService->bReady)
                pService->Post(tMessage, Wrap_140C43270(Answered_140C43270(tName, static_cast<Function_14008F8C0&&>(tCallback))));
        }
    }
}
