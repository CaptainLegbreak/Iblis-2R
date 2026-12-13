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

struct Captures8_1408C0990
{
	unsigned long long a[1];
};

struct Callable_1408C0990
{
	Captures8_1408C0990 tCapture0;        // +0x00
	Callable_1408C0990(const Callable_1408C0990& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_1408C0990 : SmallFunctionImplBase, Callable_1408C0990
{
	FunctionImpl_1408C0990(const Callable_1408C0990& tCallable) : Callable_1408C0990(static_cast<const Callable_1408C0990&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001408C09B0
	SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_1408C0990::Destroy(unsigned int nFlags);   // 0x000000014005F330
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x00000001408C0990
SmallFunctionImplBase* FunctionImpl_1408C0990::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_1408C0990(static_cast<const Callable_1408C0990&>(*this));
}
