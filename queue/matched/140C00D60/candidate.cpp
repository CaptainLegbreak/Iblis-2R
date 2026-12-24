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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void* AllocPayload_14007E0E0(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (void* (*)(IAllocator_415AEB00*, size_t, size_t))pAllocator->pVtbl->pSlots[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The copy and the move of a blz::function.
struct Payload_1412F4B00
{
    unsigned long long aValue[5];
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
struct Payload_1410B91F0
{
    unsigned long long aValue[5];
    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* sub_000000014007F240(unsigned int nFlags);   // 0x000000014005F160
	virtual void sub_0000000140C053A0() = 0;
	virtual void sub_000000014007E850() = 0;
	virtual FunctionImplBase* sub_0000000140C05320(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* sub_0000000140C05360(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14007E0E0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    Function_14007E0E0(const Function_14007E0E0& tOther) { ::new ((void*)this) Payload_1412F4B00((const Payload_1412F4B00&)tOther); }
    Function_14007E0E0(Function_14007E0E0&& tOther) { ::new ((void*)this) Payload_1410B91F0((const Payload_1410B91F0&)tOther); }
    template <class Impl, class Callable>
    Function_14007E0E0(Impl*, Callable tCallable) : nValue(1)
    {
        void* pWhere = (sizeof(Impl) <= 0x28 && alignof(Impl) <= 8) ? (void*)this : AllocPayload_14007E0E0(sizeof(Impl));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl(static_cast<Callable&&>(tCallable));
    }
    ~Function_14007E0E0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->sub_000000014007F240(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// The job: the callback it calls.
struct Callable_140C00D60
{
    Function_14007E0E0 tCallback;                   // +0x00

    Callable_140C00D60(const Function_14007E0E0& f) : tCallback(f) {}
    Callable_140C00D60(Callable_140C00D60&& other) : tCallback(static_cast<Function_14007E0E0&&>(other.tCallback)) {}
};

struct FunctionImpl_140C00D60 : FunctionImplBase, Callable_140C00D60
{
	FunctionImpl_140C00D60(Callable_140C00D60&& tCallable) : Callable_140C00D60(static_cast<Callable_140C00D60&&>(tCallable)) {}
	void* sub_000000014007F240(unsigned int nFlags) override;   // 0x000000014007F240
	void sub_0000000140C053A0() override;   // 0x0000000140C053A0
	void sub_000000014007E850() override;   // 0x000000014007E850
	FunctionImplBase* sub_0000000140C05320(FunctionStorage& tWhere) const override;   // 0x0000000140C05320
	FunctionImplBase* sub_0000000140C05360(FunctionStorage& tWhere) override;   // 0x0000000140C05360
	void* GetCallable() override;   // 0x000000014005F0E0
};

void sub_00000001407483B0(void* pUnused, Function_14007E0E0* pJob);   // 0x00000001407483B0

// 0x0000000140C00D60
void sub_0000000140C00D60(void* pUnused, const Function_14007E0E0& tCallback)
{
    Function_14007E0E0 tJob((FunctionImpl_140C00D60*)nullptr, Callable_140C00D60(tCallback));
    sub_00000001407483B0(nullptr, &tJob);
}
