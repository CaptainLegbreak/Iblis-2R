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

struct Captures16_1404B7B60
{
	unsigned long long a[2];
};

struct Callable_1404B7B60
{
	void* pCapture0;                       // +0x00
	Captures16_1404B7B60 tCapture1;        // +0x08
	Callable_1404B7B60(const Callable_1404B7B60& tOther) : pCapture0(tOther.pCapture0), tCapture1(tOther.tCapture1) {}
};

struct FunctionImpl_1404B7B60 : FunctionImplBase, Callable_1404B7B60
{
	FunctionImpl_1404B7B60(const Callable_1404B7B60& tCallable) : Callable_1404B7B60(static_cast<const Callable_1404B7B60&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001403DFE50
	void GetTypeInfo() override;   // 0x00000001400DD500
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001404B7B60
	void* GetCallable() override;   // 0x000000014005F300
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_1404B7B60::Destroy(unsigned int nFlags);   // 0x000000014005F380
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x00000001404B7B60
FunctionImplBase* FunctionImpl_1404B7B60::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_1404B7B60(static_cast<const Callable_1404B7B60&>(*this));
}
