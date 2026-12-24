// blz::function's CopyTo (an implementation with three virtuals): copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its capture is copied between the two vtable stores.
#include <new>

typedef unsigned long long size_t;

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

struct Captures8_1408D9B80
{
	unsigned long long a[1];
};

struct Callable_1408D9B80
{
	Captures8_1408D9B80 tCapture0;        // +0x00
	Callable_1408D9B80(const Callable_1408D9B80& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_1408D9B80 : SmallFunctionImplBase, Callable_1408D9B80
{
	FunctionImpl_1408D9B80(const Callable_1408D9B80& tCallable) : Callable_1408D9B80(static_cast<const Callable_1408D9B80&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001408D9BA0
	SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_1408D9B80::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x00000001408D9B80
SmallFunctionImplBase* FunctionImpl_1408D9B80::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_1408D9B80(static_cast<const Callable_1408D9B80&>(*this));
}
