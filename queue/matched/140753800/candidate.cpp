// blz::function's CopyTo (an implementation with three virtuals): copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its captures are copied between the two vtable stores.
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

struct Captures16_140753800
{
	unsigned long long a[2];
};

struct Callable_140753800
{
	Captures16_140753800 tCapture0;        // +0x00
	Callable_140753800(const Callable_140753800& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_140753800 : SmallFunctionImplBase, Callable_140753800
{
	FunctionImpl_140753800(const Callable_140753800& tCallable) : Callable_140753800(static_cast<const Callable_140753800&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000140753820
	SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_140753800::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x0000000140753800
SmallFunctionImplBase* FunctionImpl_140753800::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_140753800(static_cast<const Callable_140753800&>(*this));
}
