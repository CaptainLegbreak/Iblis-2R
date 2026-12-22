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

struct Record_1410FE5D0;
Record_1410FE5D0* sub_00000001410FE5D0(Record_1410FE5D0* pThis, const Record_1410FE5D0* pOther);   // 0x00000001410FE5D0
struct Object_1407C28C0;
void sub_00000001407C28C0(Object_1407C28C0* pThis);   // 0x00000001407C28C0

struct Owned_1410FE430
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

// An owned object: moved from its holder, deleted with it.
struct OwnedPointer_1410FE430
{
    Owned_1410FE430* p;                             // 0x00

    Owned_1410FE430* Release()
    {
        Owned_1410FE430* const pOld = p;
        p = nullptr;
        return pOld;
    }
    OwnedPointer_1410FE430(OwnedPointer_1410FE430&& t) : p(t.Release()) {}
    ~OwnedPointer_1410FE430()
    {
        if (p)
            p->DeletingDestructor(1);
    }
};

struct String_1410FE430
{
    void* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    long long nCapacity;                            // 0x10, negative: storage not owned
    unsigned long long nInline0;                    // 0x18
    unsigned long long nInline1;                    // 0x20
};

// Four strings and a value; the last string frees its own storage here, the others in 0x1407C28C0.
struct Values_1410FE430
{
    String_1410FE430 tFirst;                        // 0x00
    String_1410FE430 tSecond;                       // 0x28
    String_1410FE430 tThird;                        // 0x50
    unsigned long long nValue;                      // 0x78
    String_1410FE430 tLast;                         // 0x80

    Values_1410FE430(const Values_1410FE430& t) { sub_00000001410FE5D0(reinterpret_cast<Record_1410FE5D0*>(this), reinterpret_cast<const Record_1410FE5D0*>(&t)); }
    ~Values_1410FE430()
    {
        if (tLast.nCapacity >= 0)
        {
            void* pMemory = tLast.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
        sub_00000001407C28C0(reinterpret_cast<Object_1407C28C0*>(this));
    }
};

struct Element_000000014009A570 { char aData[0x28]; };
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0

struct JobQueue_1410FE430
{
    void* pUnknown00;                               // 0x00
    unsigned char tJobs[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                             // 0x28
    _RTL_CONDITION_VARIABLE tWake;                  // 0x30
};

struct Owner_1410FE430;

// What the job keeps: its owner, the object handed over and the values.
struct Callable_1410FE430
{
    Owner_1410FE430* pOwner;                        // 0x00
    OwnedPointer_1410FE430 tObject;                 // 0x08
    Values_1410FE430 tValues;                       // 0x10

    Callable_1410FE430(Owner_1410FE430* p, OwnedPointer_1410FE430&& o, const Values_1410FE430& v) : pOwner(p), tObject(static_cast<OwnedPointer_1410FE430&&>(o)), tValues(v) {}
    Callable_1410FE430(Callable_1410FE430&& t) : pOwner(t.pOwner), tObject(static_cast<OwnedPointer_1410FE430&&>(t.tObject)), tValues(t.tValues) {}
};

struct FunctionImpl_1410FE430 : FunctionImplBase, Callable_1410FE430
{
    FunctionImpl_1410FE430(Callable_1410FE430&& t) : Callable_1410FE430(static_cast<Callable_1410FE430&&>(t)) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141102B70
    void Invoke() override;   // 0x0000000141102970
    void GetTypeInfo() override;   // 0x0000000140643030
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141102920
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141102920
    void* GetCallable() override;   // 0x000000014005F300
};

struct Owner_1410FE430
{
    void* pUnknown00;                               // 0x00
    JobQueue_1410FE430* pQueue;                     // 0x08

    void sub_00000001410FE430(const Values_1410FE430& tValues, OwnedPointer_1410FE430&& tObject);
};

// Queues a job that keeps a copy of the values and takes over the object.
// 0x00000001410FE430
void Owner_1410FE430::sub_00000001410FE430(const Values_1410FE430& tValues, OwnedPointer_1410FE430&& tObject)
{
    Function_14008F8C0 tJob((FunctionImpl_1410FE430*)nullptr, Callable_1410FE430(this, static_cast<OwnedPointer_1410FE430&&>(tObject), tValues));
    JobQueue_1410FE430* pQueue = this->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    ::new (sub_000000014009A6D0((Deque_000000014009A570*)pQueue->tJobs)) Function_14008F8C0(tJob);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tWake);
}
