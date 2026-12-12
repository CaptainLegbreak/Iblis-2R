// blz::function's CopyTo: copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its captures are copied between the two vtable stores. CopyTo and MoveTo share this code.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

struct Captures16_14005F2C0
{
	unsigned long long a[2];
};

struct Callable_14005F2C0
{
	Captures16_14005F2C0 tCapture0;        // +0x00
	Callable_14005F2C0(const Callable_14005F2C0& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_14005F2C0 : FunctionImplBase, Callable_14005F2C0
{
	FunctionImpl_14005F2C0(const Callable_14005F2C0& tCallable) : Callable_14005F2C0(static_cast<const Callable_14005F2C0&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014005F310
	void GetTypeInfo() override;   // 0x000000014005F2E0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014005F2C0
	void* GetCallable() override;   // 0x000000014005F300
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_14005F2C0::Destroy(unsigned int nFlags);   // 0x000000014005F330
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x000000014005F2C0
FunctionImplBase* FunctionImpl_14005F2C0::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_14005F2C0(static_cast<const Callable_14005F2C0&>(*this));
}
