// blz::function's CopyTo: copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its captures are copied between the two vtable stores. CopyTo and MoveTo share this code.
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

struct Captures16_140921260
{
	unsigned long long a[2];
};

struct Callable_140921260
{
	Captures16_140921260 tCapture0;        // +0x00
	Callable_140921260(const Callable_140921260& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_140921260 : FunctionImplBase, Callable_140921260
{
	FunctionImpl_140921260(const Callable_140921260& tCallable) : Callable_140921260(static_cast<const Callable_140921260&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000140921280
	void GetTypeInfo() override;   // 0x000000014005F0C0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140921260
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_140921260::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x0000000140921260
FunctionImplBase* FunctionImpl_140921260::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_140921260(static_cast<const Callable_140921260&>(*this));
}
