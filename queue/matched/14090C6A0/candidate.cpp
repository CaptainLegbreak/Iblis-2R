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

struct Owned_14090C6A0;

struct Callable_14090C6A0
{
	Owned_14090C6A0* pOwned;        // +0x00
	Callable_14090C6A0(Callable_14090C6A0&& tOther) : pOwned(tOther.pOwned) { tOther.pOwned = nullptr; }
};

struct FunctionImpl_14090C6A0 : SmallFunctionImplBase, Callable_14090C6A0
{
	FunctionImpl_14090C6A0(Callable_14090C6A0&& tCallable) : Callable_14090C6A0(static_cast<Callable_14090C6A0&&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014090C6D0
	SmallFunctionImplBase* MoveTo(FunctionStorage& tWhere) override;
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* SmallFunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_14090C6A0::Destroy(unsigned int nFlags);   // 0x000000014090C750
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x000000014090C6A0
SmallFunctionImplBase* FunctionImpl_14090C6A0::MoveTo(FunctionStorage& tWhere)
{
	return ::new (&tWhere) FunctionImpl_14090C6A0(static_cast<Callable_14090C6A0&&>(*this));
}
