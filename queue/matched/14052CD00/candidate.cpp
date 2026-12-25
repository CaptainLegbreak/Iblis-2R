// blz::function's CopyTo (an implementation with three virtuals): copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its captures are copied between the two vtable stores.
#include <new>

typedef unsigned long long size_t;

struct FunctionStorage
{
	unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
	virtual void* Destroy(unsigned int nFlags);
	virtual void Invoke() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
};

struct Captures24_14052CD00
{
	unsigned long long a[3];
};

struct Callable_14052CD00
{
	Captures24_14052CD00 tCapture0;        // +0x00
	Callable_14052CD00(const Callable_14052CD00& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_14052CD00 : FunctionImplBase, Callable_14052CD00
{
	FunctionImpl_14052CD00(const Callable_14052CD00& tCallable) : Callable_14052CD00(static_cast<const Callable_14052CD00&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014052CD30
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_14052CD00::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x000000014052CD00
FunctionImplBase* FunctionImpl_14052CD00::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_14052CD00(static_cast<const Callable_14052CD00&>(*this));
}
