// blz::function's CopyTo (an implementation with three virtuals): copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its captures are copied between the two vtable stores.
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

struct Captures16_14094B340
{
	unsigned long long a[2];
};

struct Callable_14094B340
{
	Captures16_14094B340 tCapture0;        // +0x00
	Callable_14094B340(const Callable_14094B340& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_14094B340 : SmallFunctionImplBase, Callable_14094B340
{
	FunctionImpl_14094B340(const Callable_14094B340& tCallable) : Callable_14094B340(static_cast<const Callable_14094B340&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014094B360
	SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_14094B340::Destroy(unsigned int nFlags);   // 0x000000014005F330
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x000000014094B340
SmallFunctionImplBase* FunctionImpl_14094B340::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_14094B340(static_cast<const Callable_14094B340&>(*this));
}
