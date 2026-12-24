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

struct Record_14107A130;
Record_14107A130* sub_000000014107A130(Record_14107A130* pThis, const Record_14107A130* pOther);   // 0x000000014107A130
struct Object_140751D80;
void sub_0000000140751D80(Object_140751D80* pThis);   // 0x0000000140751D80

struct Owned_141079F90
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

// An owned object: moved from its holder, deleted with it.
struct OwnedPointer_141079F90
{
    Owned_141079F90* p;                             // 0x00

    Owned_141079F90* Release()
    {
        Owned_141079F90* const pOld = p;
        p = nullptr;
        return pOld;
    }
    OwnedPointer_141079F90(OwnedPointer_141079F90&& t) : p(t.Release()) {}
    ~OwnedPointer_141079F90()
    {
        if (p)
            p->DeletingDestructor(1);
    }
};

struct String_141079F90
{
    void* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20
};

// Four strings and a value; the last string frees its own storage here, the others in 0x140751D80.
struct Values_141079F90
{
    String_141079F90 tFirst;                        // 0x00
    String_141079F90 tSecond;                       // 0x28
    String_141079F90 tThird;                        // 0x50
    unsigned long long nValue;                      // 0x78
    String_141079F90 tLast;                         // 0x80

    Values_141079F90(const Values_141079F90& t) { sub_000000014107A130(reinterpret_cast<Record_14107A130*>(this), reinterpret_cast<const Record_14107A130*>(&t)); }
    ~Values_141079F90()
    {
        if (tLast.nCapacity >= 0)
        {
            void* pMemory = tLast.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
        sub_0000000140751D80(reinterpret_cast<Object_140751D80*>(this));
    }
};

struct Element_0000000140089E70 { char aData[0x28]; };
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0

struct JobQueue_141079F90
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_141079F90;

// What the job keeps: its owner, the object handed over and the values.
struct Callable_141079F90
{
    Owner_141079F90* pOwner;                        // 0x00
    OwnedPointer_141079F90 tObject;                 // 0x08
    Values_141079F90 tValues;                       // 0x10

    Callable_141079F90(Owner_141079F90* p, OwnedPointer_141079F90&& o, const Values_141079F90& v) : pOwner(p), tObject(static_cast<OwnedPointer_141079F90&&>(o)), tValues(v) {}
    Callable_141079F90(Callable_141079F90&& t) : pOwner(t.pOwner), tObject(static_cast<OwnedPointer_141079F90&&>(t.tObject)), tValues(t.tValues) {}
};

struct FunctionImpl_141079F90 : FunctionImplBase, Callable_141079F90
{
    FunctionImpl_141079F90(Callable_141079F90&& t) : Callable_141079F90(static_cast<Callable_141079F90&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014107E7B0
    void Invoke() override;   // 0x000000014107E5B0
    void GetTypeInfo() override;   // 0x00000001405D36C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014107E560
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014107E560
    void* GetCallable() override;   // 0x000000014005F0E0
};

struct Owner_141079F90
{
    void* pUnknown00;                               // 0x00
    JobQueue_141079F90* pQueue;                     // 0x08

    void sub_0000000141079F90(const Values_141079F90& tValues, OwnedPointer_141079F90&& tObject);
};

// Queues a job that keeps a copy of the values and takes over the object.
// 0x0000000141079F90
void Owner_141079F90::sub_0000000141079F90(const Values_141079F90& tValues, OwnedPointer_141079F90&& tObject)
{
    Function_14007FF80 tJob((FunctionImpl_141079F90*)nullptr, Callable_141079F90(this, static_cast<OwnedPointer_141079F90&&>(tObject), tValues));
    JobQueue_141079F90* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_0000000140089FD0((Deque_0000000140089E70*)pQueue->tJobs)) Function_14007FF80(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
