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
// A callback that does nothing.
struct Kept_1411064D0 {};
struct KeptImpl_1411064D0 : FunctionImplBase, Kept_1411064D0
{
    KeptImpl_1411064D0(Kept_1411064D0&& t) : Kept_1411064D0(static_cast<Kept_1411064D0&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x000000014005F410
    void GetTypeInfo() override;   // 0x000000014006C580
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014009A890
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014009A890
    void* GetCallable() override;   // 0x000000014005F300
};

struct Message_00000001411765B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    void MergeFrom(const Message_00000001411765B0& tFrom);   // 0x00000001411765B0
    __forceinline void CopyFrom(const Message_00000001411765B0& tFrom)
    {
        if (&tFrom == this)
            return;
        Clear();
        MergeFrom(tFrom);
    }

    void* pMetadata;                                // 0x08
    unsigned int aHasBits;                          // 0x10
    int nCachedSize;                                // 0x14
    int n18;                                        // 0x18
    int n1C;                                        // 0x1C
    int n20;                                        // 0x20
};
struct Message_0000000141177B00
{
    void* pVtbl;                                    // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits;                          // 0x10
    int nCachedSize;                                // 0x14
    void* f_18;                                     // 0x18
    Message_00000001411765B0* f_20;                 // 0x20

    static Message_0000000141177B00* default_instance_;   // 0x0000000141E0F938

    __forceinline const Message_00000001411765B0& second() const { return f_20 != nullptr ? *f_20 : *default_instance_->f_20; }
};

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
struct Lock_1411064D0
{
    _RTL_CRITICAL_SECTION* pSection;
    bool bOwned;

    __forceinline Lock_1411064D0(_RTL_CRITICAL_SECTION& t) : pSection(&t), bOwned(false) { EnterCriticalSection(pSection); bOwned = true; }
    __forceinline ~Lock_1411064D0() { if (bOwned) LeaveCriticalSection(pSection); }
};
struct Owner_141106790
{
    char aUnknown00[0x40];
    Message_00000001411765B0 tGame;                 // 0x40
    _RTL_CRITICAL_SECTION tSection;                 // 0x68

    void sub_0000000141106790(const Message_00000001411765B0& tMessage, Function_14008F8C0&& tCallback);   // 0x0000000141106790
    __forceinline void CopyGame(const Message_00000001411765B0& t) { if (&t != &tGame) { tGame.Clear(); tGame.MergeFrom(t); } }
    void sub_00000001411064D0(const Message_0000000141177B00& tMessage);
};

// Takes over the message's second part and sends it on, with nothing to do on the answer.
// 0x00000001411064D0
void Owner_141106790::sub_00000001411064D0(const Message_0000000141177B00& tMessage)
{
    Lock_1411064D0 tLock(tSection);
    tGame.CopyFrom(tMessage.second());
    sub_0000000141106790(tMessage.second(), Function_14008F8C0((KeptImpl_1411064D0*)nullptr, Kept_1411064D0()));
}
