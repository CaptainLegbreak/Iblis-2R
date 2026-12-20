// blz::function's assignment from a callable: a function made from the callable is swapped in through a temporary
// (three moves, 0x14008F8C0) and what is left is destroyed. The implementation's vtable (0x141737CE8) is
// FunctionImplBase's layout, as 0x140365A90 proves it.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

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

struct Captures32_140518CA0
{
	unsigned long long a[4];
};

struct Callable_140518CA0
{
	Captures32_140518CA0 tCapture0;        // +0x00
	Callable_140518CA0(const Callable_140518CA0& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_140518CA0 : FunctionImplBase, Callable_140518CA0
{
	FunctionImpl_140518CA0(const Callable_140518CA0& tCallable) : Callable_140518CA0(tCallable) {}
	void Invoke() override;   // 0x0000000140519D10
	void GetTypeInfo() override;   // 0x000000014006C9D0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140519CE0
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140519CE0
	void* GetCallable() override;   // 0x000000014005F300
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C82170
{
    virtual void Destroy(unsigned int nFlags);
};

__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140C82170* pHeld = pTagged->bHeap ? (Held_140C82170*)(pTagged->nValue & ~1ull) : (Held_140C82170*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

// A function's storage: the tagged implementation, inline when it fits the 0x28 bytes.
union Function_140518CA0
{
    Tagged14005F1C0 tTagged;
    unsigned long long aStorage[5];
};

// 0x0000000140518CA0
Function_140518CA0* sub_0000000140518CA0(Function_140518CA0* pThis, const Callable_140518CA0* pCallable)
{
    Function_140518CA0 tNew;
    ::new (&tNew) FunctionImpl_140518CA0(*pCallable);
    Function_140518CA0 tTemp;
    tTemp.tTagged.nValue = 1;
    sub_000000014008F8C0(&tTemp.tTagged.nValue, &tNew.tTagged.nValue);
    DestroyHeld(&tNew.tTagged);
    sub_000000014008F8C0(&tNew.tTagged.nValue, &pThis->tTagged.nValue);
    DestroyHeld(&pThis->tTagged);
    sub_000000014008F8C0(&pThis->tTagged.nValue, &tTemp.tTagged.nValue);
    DestroyHeld(&tTemp.tTagged);
    DestroyHeld(&tNew.tTagged);
    return pThis;
}
