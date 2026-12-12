// blz::function's MoveTo (an implementation with three virtuals): moves the implementation object into the
// destination's inline storage. The callable is a base of the implementation and owns one pointer, which the move
// takes over and clears in the source.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct SmallFunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);
	virtual void Invoke() = 0;
	virtual SmallFunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
};

struct Owned_140950440;

struct Callable_140950440
{
	Owned_140950440* pOwned;        // +0x00
	Callable_140950440(Callable_140950440&& tOther) : pOwned(tOther.pOwned) { tOther.pOwned = nullptr; }
};

struct FunctionImpl_140950440 : SmallFunctionImplBase, Callable_140950440
{
	FunctionImpl_140950440(Callable_140950440&& tCallable) : Callable_140950440(static_cast<Callable_140950440&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000140950470
	SmallFunctionImplBase* MoveTo(FunctionStorage& tWhere) override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_140950440::Destroy(unsigned int nFlags);   // 0x00000001409504F0
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x0000000140950440
SmallFunctionImplBase* FunctionImpl_140950440::MoveTo(FunctionStorage& tWhere)
{
	return ::new (&tWhere) FunctionImpl_140950440(static_cast<Callable_140950440&&>(*this));
}
