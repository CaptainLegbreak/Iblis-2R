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

struct Captures24_1405AF870
{
	unsigned long long a[3];
};

struct Callable_1405AF870
{
	Captures24_1405AF870 tCapture0;        // +0x00
	Callable_1405AF870(const Callable_1405AF870& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_1405AF870 : FunctionImplBase, Callable_1405AF870
{
	FunctionImpl_1405AF870(const Callable_1405AF870& tCallable) : Callable_1405AF870(static_cast<const Callable_1405AF870&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001405AF8A0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_1405AF870::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x00000001405AF870
FunctionImplBase* FunctionImpl_1405AF870::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_1405AF870(static_cast<const Callable_1405AF870&>(*this));
}
