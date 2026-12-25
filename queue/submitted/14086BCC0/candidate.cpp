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

struct Captures24_14086BCC0
{
	unsigned long long a[3];
};

struct Callable_14086BCC0
{
	Captures24_14086BCC0 tCapture0;        // +0x00
	Callable_14086BCC0(const Callable_14086BCC0& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_14086BCC0 : FunctionImplBase, Callable_14086BCC0
{
	FunctionImpl_14086BCC0(const Callable_14086BCC0& tCallable) : Callable_14086BCC0(static_cast<const Callable_14086BCC0&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014086BCF0
	void GetTypeInfo() override;   // 0x00000001400C5CF0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014086BCC0
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_14086BCC0::Destroy(unsigned int nFlags);   // 0x000000014005F110
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x000000014086BCC0
FunctionImplBase* FunctionImpl_14086BCC0::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_14086BCC0(static_cast<const Callable_14086BCC0&>(*this));
}
