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

struct Captures16_1407BC380
{
	unsigned long long a[2];
};

struct Callable_1407BC380
{
	Captures16_1407BC380 tCapture0;        // +0x00
	Callable_1407BC380(const Callable_1407BC380& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_1407BC380 : SmallFunctionImplBase, Callable_1407BC380
{
	FunctionImpl_1407BC380(const Callable_1407BC380& tCallable) : Callable_1407BC380(static_cast<const Callable_1407BC380&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001407BC3A0
	SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_1407BC380::Destroy(unsigned int nFlags);   // 0x000000014005F330
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x00000001407BC380
SmallFunctionImplBase* FunctionImpl_1407BC380::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_1407BC380(static_cast<const Callable_1407BC380&>(*this));
}
