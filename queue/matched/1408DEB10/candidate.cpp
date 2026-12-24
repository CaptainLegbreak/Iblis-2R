// blz::function's MoveTo (an implementation with three virtuals): moves the implementation object into the
// destination's inline storage. The callable is a base of the implementation and owns one pointer, which the move
// takes over and clears in the source.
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
	virtual SmallFunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
};

struct Owned_1408DEB10;

struct Callable_1408DEB10
{
	Owned_1408DEB10* pOwned;        // +0x00
	Callable_1408DEB10(Callable_1408DEB10&& tOther) : pOwned(tOther.pOwned) { tOther.pOwned = nullptr; }
};

struct FunctionImpl_1408DEB10 : SmallFunctionImplBase, Callable_1408DEB10
{
	FunctionImpl_1408DEB10(Callable_1408DEB10&& tCallable) : Callable_1408DEB10(static_cast<Callable_1408DEB10&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001408DEB40
	SmallFunctionImplBase* MoveTo(FunctionStorage& tWhere) override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_1408DEB10::Destroy(unsigned int nFlags);   // 0x00000001408DEBC0
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x00000001408DEB10
SmallFunctionImplBase* FunctionImpl_1408DEB10::MoveTo(FunctionStorage& tWhere)
{
	return ::new (&tWhere) FunctionImpl_1408DEB10(static_cast<Callable_1408DEB10&&>(*this));
}
