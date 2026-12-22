extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Wraps a copy of a callback in a blz::function job of its own and hands it to the job runner.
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

inline void* AllocPayload_14008D6F0(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The copy and the move of a blz::function.
struct Payload_1413832F0
{
    unsigned long long aValue[5];
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
struct Payload_14113D830
{
    unsigned long long aValue[5];
    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

struct Owner_141100D60;
struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* sub_000000014008ECC0(unsigned int nFlags);   // 0x000000014005F380
	virtual void sub_0000000140C80CD0() = 0;
	virtual void sub_000000014008E2D0() = 0;
	virtual FunctionImplBase* sub_0000000140C80C50(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* sub_0000000140C80C90(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14008D6F0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14008D6F0(const Function_14008D6F0& tOther) { ::new ((void*)this) Payload_1413832F0((const Payload_1413832F0&)tOther); }
    Function_14008D6F0(Function_14008D6F0&& tOther) { ::new ((void*)this) Payload_14113D830((const Payload_14113D830&)tOther); }
    template <class Impl, class Callable>
    Function_14008D6F0(Impl*, Callable tCallable, Owner_141100D60* p) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14008D6F0(sizeof(Impl));
        if ((int)(long long)p) { _ReadWriteBarrier(); }
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
        
    }
    ~Function_14008D6F0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->sub_000000014008ECC0(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Runner_14113BF20;
struct Owner_141100D60
{
    char unk0x00[0x28];
    Runner_14113BF20* pRunner;                      // +0x28
};
struct Handler_141100D60
{
    void (*pfn)(); Handler_141100D60(void (*p)()) : pfn(p) {} Handler_141100D60(const Handler_141100D60& o) : pfn(o.pfn) {} 
};
void sub_0000000141100EA0();   // 0x0000000141100EA0

// The job: the function it runs, and the arguments bound to it: the callback and the object it belongs to.
struct Arguments_141100D60
{
    Function_14008D6F0 tCallback;                   // +0x00
    char unk0x28[0x10];
    Owner_141100D60* pOwner;                        // +0x38

    Arguments_141100D60(const Function_14008D6F0& f, Owner_141100D60* p) : tCallback(f), pOwner(p) {}
    Arguments_141100D60(Arguments_141100D60&& other)
        : tCallback(static_cast<Function_14008D6F0&&>(other.tCallback)), pOwner(other.pOwner)
    {
    }
};
struct Callable_141100D60
{
    Handler_141100D60 pfnRun;                       // +0x00
    Arguments_141100D60 tArguments;                 // +0x08

    Callable_141100D60(void (*pfn)(), const Function_14008D6F0& f, Owner_141100D60* p) : pfnRun{pfn}, tArguments(f, p) {}
    Callable_141100D60(Callable_141100D60&& other)
        : pfnRun(other.pfnRun), tArguments(static_cast<Arguments_141100D60&&>(other.tArguments))
    {
    }
};

struct FunctionImpl_141100D60 : FunctionImplBase, Callable_141100D60
{
	FunctionImpl_141100D60(Callable_141100D60&& tCallable) : Callable_141100D60(static_cast<Callable_141100D60&&>(tCallable)) {}
	void* sub_000000014008ECC0(unsigned int nFlags) override;   // 0x0000000141102DF0
	void sub_0000000140C80CD0() override;   // 0x00000001410F7BF0
	void sub_000000014008E2D0() override;   // 0x0000000140A5C7A0
	FunctionImplBase* sub_0000000140C80C50(FunctionStorage& tWhere) const override;   // 0x0000000141102190
	FunctionImplBase* sub_0000000140C80C90(FunctionStorage& tWhere) override;   // 0x00000001411021F0
	void* GetCallable() override;   // 0x000000014005F300
};

void sub_000000014113BF20(Runner_14113BF20* pRunner, unsigned int nId, Function_14008D6F0* pJob);   // 0x000000014113BF20

// 0x0000000141100D60
void sub_0000000141100D60(Owner_141100D60* pOwner, unsigned int nId, const Function_14008D6F0& tCallback)
{
    Runner_14113BF20* pRunner = pOwner->pRunner;
    Function_14008D6F0 tJob((FunctionImpl_141100D60*)nullptr, Callable_141100D60(&sub_0000000141100EA0, tCallback, pOwner), pOwner);
    sub_000000014113BF20(pRunner, nId, &tJob);
}
