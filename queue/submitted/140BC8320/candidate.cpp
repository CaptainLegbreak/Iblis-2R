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

// The same base for a callable with arguments: a class of its own, so the compiler doesn't know that the two tables are one.
struct CallbackImplBase
{
	virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual CallbackImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual CallbackImplBase* MoveTo(FunctionStorage& tWhere) = 0;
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

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

struct Message_00000001410F1350
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18
    int f_1C;                                       // 0x1C

    __forceinline Message_00000001410F1350(const Message_00000001410F1350& from) : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
// Non-original noalias: the link saw that the lock leaves the message on the stack alone, so its bits stay in a register.
extern "C" __declspec(dllimport) __declspec(noalias) void EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long nCount, long* pPrevious);

// The message as this function holds it.
struct Local_140BC8320
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    int f_18;                                       // 0x18

    __forceinline Local_140BC8320() : pVtbl((void**)g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
    }
    __forceinline ~Local_140BC8320()
    {
        pVtbl = (void**)g_00000001416DE3E8;
        sub_0000000140A02FE0(&internal_metadata);
    }
    template <class Entry> void Set(const Entry& t) { const int n = t.nLow; has_bits[0] |= 1; f_18 = n; }
    operator const Message_00000001410F1350&() const { return *(const Message_00000001410F1350*)this; }
};

struct Text_140BC8320
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08

    __forceinline Text_140BC8320(const Text_140BC8320& t) : pData(t.pData), nSize(t.nSize) {}
};

struct String_000000014005D040
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18

    __forceinline String_000000014005D040(const Text_140BC8320& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    String_000000014005D040(String_000000014005D040&& tOther);   // 0x000000014005D040
};

// Counts readers; the semaphore is held while there are any.
struct Lock_140BC8ED0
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
struct Held_140BC8ED0
{
    Lock_140BC8ED0* pLock;                          // 0x00
    bool bOwned;                                    // 0x08

    __forceinline Held_140BC8ED0() : pLock(nullptr), bOwned(false) {}
};
struct Guard_140BC8ED0
{
    Held_140BC8ED0 tReader;                         // 0x00
    Held_140BC8ED0 tWriter;                         // 0x10
    int nKind;                                      // 0x20
    int nMode;                                      // 0x24
    bool bFlag28;                                   // 0x28

    __forceinline Guard_140BC8ED0(int nKind_) : nKind(nKind_), nMode(2), bFlag28(false) {}
    __forceinline ~Guard_140BC8ED0()
    {
        if (tWriter.bOwned)
            tWriter.pLock->UnlockWriter();
        if (tReader.bOwned)
            tReader.pLock->UnlockReader();
    }
};

struct Array_140B8F940;
void sub_0000000140B8F940(Array_140B8F940* pArray);   // 0x0000000140B8F940
struct Info_140BCB030;
struct Result_140BCB030;
struct Infos_140BC8320
{
    Info_140BCB030* pData;                          // 0x00
    unsigned long long nCount;                      // 0x08
    long long nCapacity;                            // 0x10

    __forceinline Infos_140BC8320() : pData(nullptr), nCount(0), nCapacity(0) {}
    __forceinline ~Infos_140BC8320() { sub_0000000140B8F940((Array_140B8F940*)this); }
};

struct Owner_140BCB030;
bool sub_0000000140BCB030(Owner_140BCB030* pThis, Info_140BCB030* pInfo, Result_140BCB030* pResult, void* pContext);   // 0x0000000140BCB030
struct Catalog_140BC8320
{
    void sub_0000000140BCDCC0(const Text_140BC8320& tName, Infos_140BC8320& tOut);   // 0x0000000140BCDCC0
    bool sub_0000000140BCB110(const Text_140BC8320& tName, Local_140BC8320& tOut);   // 0x0000000140BCB110
    bool sub_0000000140BCB690(const Local_140BC8320& tMessage, Guard_140BC8ED0& tGuard);   // 0x0000000140BCB690
    void sub_0000000140BCBA00(const Local_140BC8320& tMessage, bool bFlag, Guard_140BC8ED0& tGuard);   // 0x0000000140BCBA00
};
struct Store_140BC8320
{
    char aUnknown00[0xF0];
    Catalog_140BC8320 tCatalog;                      // 0xF0
};
struct HashMap_140B9EE60;
void* sub_0000000140B9EE60(const HashMap_140B9EE60* pMap);   // 0x0000000140B9EE60

struct ResultCallback_140BC8320
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke(const int& nError, const Text_140BC8320& tName);
};
__forceinline void Call_140BC8320(Function_14007FF80& tCallback, int nError, const Text_140BC8320& tName)
{
    ((ResultCallback_140BC8320*)tCallback.Get())->Invoke(nError, tName);
}

struct Service_140BC8320;
struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_140BC8320
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

// The callback as the job keeps it.
struct KeptCallback_140BC8320
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    KeptCallback_140BC8320(const Function_14007FF80& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    KeptCallback_140BC8320(const KeptCallback_140BC8320& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~KeptCallback_140BC8320() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// The callback as the answer keeps it.
struct MovedCallback_140BC8320
{
    unsigned long long nValue;
    void* pInline0;
    void* pInline1;
    void* pInline2;
    void* pInline3;

    MovedCallback_140BC8320(Function_14007FF80&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    MovedCallback_140BC8320(MovedCallback_140BC8320&& tOther) { sub_00000001400660D0(&nValue, &tOther.nValue); }
    ~MovedCallback_140BC8320() { ((Function_14007FF80*)this)->~Function_14007FF80(); }
};

// What the job keeps: its owner, a copy of the message and the callback.
struct Object_141064450
{
    Service_140BC8320* pOwner;   // 0x00
    Message_00000001410F1350 tMessage;   // 0x08
    KeptCallback_140BC8320 tCallback;   // 0x28

    Object_141064450(Service_140BC8320* pOwner_, const Message_00000001410F1350& tMessage_, const Function_14007FF80& tCallback_)
        : pOwner(pOwner_), tMessage(tMessage_), tCallback(tCallback_) {}
    Object_141064450(Object_141064450&& t)
        : pOwner(t.pOwner), tMessage(static_cast<Message_00000001410F1350&&>(t.tMessage)), tCallback(static_cast<KeptCallback_140BC8320&&>(t.tCallback)) {}
    ~Object_141064450();   // 0x0000000141064450
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct FunctionImpl_140BC8320 : FunctionImplBase, Object_141064450
{
    FunctionImpl_140BC8320(Object_141064450&& t) : Object_141064450(static_cast<Object_141064450&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141064CA0
    void Invoke() override;   // 0x0000000141075650
    void GetTypeInfo() override;   // 0x0000000140B95940
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x00000001410755C0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001410755D0
    void* GetCallable() override;   // 0x000000014005F0E0
};

// What the answer keeps: the name and the callback handed over.
struct Answered_140BC8320
{
    String_000000014005D040 tName;   // 0x00
    MovedCallback_140BC8320 tCallback;   // 0x28

    Answered_140BC8320(const Text_140BC8320& tName_, Function_14007FF80&& tCallback_)
        : tName(tName_), tCallback(static_cast<Function_14007FF80&&>(tCallback_)) {}
    Answered_140BC8320(Answered_140BC8320&& t)
        : tName(static_cast<String_000000014005D040&&>(t.tName)), tCallback(static_cast<MovedCallback_140BC8320&&>(t.tCallback)) {}
    ~Answered_140BC8320();   // 0x0000000140BC82C0
    // iblis: differs its own unit writes the destructor as a function of the object
};

struct AnsweredImpl_140BC8320 : CallbackImplBase, Answered_140BC8320
{
    AnsweredImpl_140BC8320(Answered_140BC8320&& t) : Answered_140BC8320(static_cast<Answered_140BC8320&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140BC8E60
    void Invoke() override;   // 0x0000000140BC8CE0
    void GetTypeInfo() override;   // 0x0000000140B95940
    CallbackImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140BC8C20
    CallbackImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140BC8C80
    void* GetCallable() override;   // 0x000000014005F0E0
};

static __forceinline Function_14007FF80 Wrap_140BC8320(Answered_140BC8320 tKept)
{
    return Function_14007FF80((AnsweredImpl_140BC8320*)nullptr, static_cast<Answered_140BC8320&&>(tKept));
}
struct Entry_140BC8320
{
    char aUnknown00[0x18];
    union
    {
        unsigned long long nCode;                   // 0x18
        int nLow;                                   // 0x18
    };
    char aUnknown20[0x18];
};
struct Entries_140BC8320
{
    Entry_140BC8320* pData;
    unsigned long long nSize;
    Entry_140BC8320* begin() { return pData; }
    Entry_140BC8320* end() { return pData + nSize; }
};
inline Entry_140BC8320* FindIf(Entry_140BC8320* p, Entry_140BC8320* pEnd, const Local_140BC8320& tFrom)
{
    for (; p != pEnd; ++p)
        if (p->nCode == (unsigned int)tFrom.f_18)
            break;
    return p;
}
struct Service_140BC8320
{
    void* pUnknown00;                               // 0x00
    JobQueue_140BC8320* pQueue;                     // 0x08
    char aUnknown10[0x70 - 0x10];
    bool bReady;                                    // 0x70
    Entry_140BC8320* pEntries;                      // 0x78
    unsigned long long nEntries;                    // 0x80
    void* pUnknown88;                               // 0x88
    _RTL_CRITICAL_SECTION tEntriesLock;                      // 0x90
    // Writes the code to the message when the service has an entry for it.
    __forceinline void Find(const Local_140BC8320& tFrom, Local_140BC8320& tOut)
    {
        EnterCriticalSection(&tEntriesLock);
        Entries_140BC8320& t = *(Entries_140BC8320*)&pEntries;
        Entry_140BC8320* p = FindIf(t.begin(), t.end(), tFrom);
        if (p != t.end())
            tOut.Set(*p);
        LeaveCriticalSection(&tEntriesLock);
    }

    __forceinline void Post(const Message_00000001410F1350& tMessage, const Function_14007FF80& tCallback)
    {
        Function_14007FF80 tJob((FunctionImpl_140BC8320*)nullptr, Object_141064450(this, tMessage, tCallback));
        JobQueue_140BC8320* pQueue = this->pQueue;
        AcquireSRWLockExclusive(&pQueue->tLock);
        ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
        ReleaseSRWLockExclusive(&pQueue->tLock);
        WakeConditionVariable(&pQueue->tWake);
    }
};

struct Owner_140BC8320
{
    Store_140BC8320* pStore;                    // 0x00

    void sub_0000000140BC8320(const Text_140BC8320& tName, Function_14007FF80&& tCallback);
};

// Looks the name up in the store's catalog. What the catalog holds already is dropped from it; when the service knows
// the code, the message is queued there and the service answers the callback, otherwise a drop answers it at once.
// 0x0000000140BC8320
void Owner_140BC8320::sub_0000000140BC8320(const Text_140BC8320& tName, Function_14007FF80&& tCallback)
{
    if (pStore == nullptr)
        return;

    Local_140BC8320 tMessage;
    Infos_140BC8320 tInfos;
    pStore->tCatalog.sub_0000000140BCDCC0(tName, tInfos);
    if (tInfos.nCount == 1)
    {
        Guard_140BC8ED0 tGuard(0);
        sub_0000000140BCB030((Owner_140BCB030*)&pStore->tCatalog, tInfos.pData, (Result_140BCB030*)&tMessage, &tGuard);
    }
    else if (tInfos.nCount == 0)
    {
        Text_140BC8320 tCopy = tName;
        pStore->tCatalog.sub_0000000140BCB110(tCopy, tMessage);
    }
    if (tMessage.has_bits[0] & 1)
    {
        bool bDone = false;
        bool bFound;
        {
            Guard_140BC8ED0 tGuard(0);
            bFound = pStore->tCatalog.sub_0000000140BCB690(tMessage, tGuard);
        }
        if (bFound)
        {
            {
                Guard_140BC8ED0 tGuard(1);
                pStore->tCatalog.sub_0000000140BCBA00(tMessage, false, tGuard);
            }
            bDone = true;
        }
        Service_140BC8320* pService = (Service_140BC8320*)sub_0000000140B9EE60((const HashMap_140B9EE60*)pStore);
        if (pService->bReady)
        {
            Local_140BC8320 tRequest;
            pService->Find(tMessage, tRequest);
            if (tRequest.has_bits[0] & 1)
            {
                bDone = false;
                pService->Post(tRequest, Wrap_140BC8320(Answered_140BC8320(tName, static_cast<Function_14007FF80&&>(tCallback))));
            }
        }
        if (bDone)
            Call_140BC8320(tCallback, 0, tName);
    }
}
