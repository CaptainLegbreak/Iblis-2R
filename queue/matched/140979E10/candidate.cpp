// blz::function's CopyTo (an implementation with three virtuals): copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its capture is copied between the two vtable stores.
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
	virtual SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
};

struct Captures8_140979E10
{
	unsigned long long a[1];
};

struct Callable_140979E10
{
	Captures8_140979E10 tCapture0;        // +0x00
	Callable_140979E10(const Callable_140979E10& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_140979E10 : SmallFunctionImplBase, Callable_140979E10
{
	FunctionImpl_140979E10(const Callable_140979E10& tCallable) : Callable_140979E10(static_cast<const Callable_140979E10&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000140979E30
	SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_140979E10::Destroy(unsigned int nFlags);   // 0x000000014005F330
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x0000000140979E10
SmallFunctionImplBase* FunctionImpl_140979E10::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_140979E10(static_cast<const Callable_140979E10&>(*this));
}
