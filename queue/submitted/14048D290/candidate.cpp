// blz::function's MoveTo: moves the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its captures are copied between the two vtable stores. Here CopyTo (0x14048D270) is its own function.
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
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

struct Captures16_14048D290
{
	unsigned long long a[2];
};

struct Callable_14048D290
{
	Captures16_14048D290 tCapture0;        // +0x00
	Callable_14048D290(const Callable_14048D290& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_14048D290 : FunctionImplBase, Callable_14048D290
{
	FunctionImpl_14048D290(const Callable_14048D290& tCallable) : Callable_14048D290(static_cast<const Callable_14048D290&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014048D2B0
	void GetTypeInfo() override;   // 0x000000014005F0C0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014048D270
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_14048D290::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x000000014048D290
FunctionImplBase* FunctionImpl_14048D290::MoveTo(FunctionStorage& tWhere)
{
	return ::new (&tWhere) FunctionImpl_14048D290(static_cast<const Callable_14048D290&>(*this));
}
