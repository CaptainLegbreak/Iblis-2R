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

struct Captures8_14084EE50
{
	unsigned long long a[1];
};

struct Callable_14084EE50
{
	Captures8_14084EE50 tCapture0;        // +0x00
	Callable_14084EE50(const Callable_14084EE50& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_14084EE50 : SmallFunctionImplBase, Callable_14084EE50
{
	FunctionImpl_14084EE50(const Callable_14084EE50& tCallable) : Callable_14084EE50(static_cast<const Callable_14084EE50&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014084EE70
	SmallFunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_14084EE50::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x000000014084EE50
SmallFunctionImplBase* FunctionImpl_14084EE50::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_14084EE50(static_cast<const Callable_14084EE50&>(*this));
}
