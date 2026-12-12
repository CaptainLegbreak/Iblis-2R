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

struct Owned_14097F240;

struct Callable_14097F240
{
	Owned_14097F240* pOwned;        // +0x00
	Callable_14097F240(Callable_14097F240&& tOther) : pOwned(tOther.pOwned) { tOther.pOwned = nullptr; }
};

struct FunctionImpl_14097F240 : SmallFunctionImplBase, Callable_14097F240
{
	FunctionImpl_14097F240(Callable_14097F240&& tCallable) : Callable_14097F240(static_cast<Callable_14097F240&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014097F270
	SmallFunctionImplBase* MoveTo(FunctionStorage& tWhere) override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_14097F240::Destroy(unsigned int nFlags);   // 0x000000014097F2F0
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x000000014097F240
SmallFunctionImplBase* FunctionImpl_14097F240::MoveTo(FunctionStorage& tWhere)
{
	return ::new (&tWhere) FunctionImpl_14097F240(static_cast<Callable_14097F240&&>(*this));
}
