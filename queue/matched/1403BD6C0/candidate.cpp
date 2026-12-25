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

struct Captures8_1403BD6C0
{
	unsigned long long a[1];
};

struct Captures48_1403BD6C0
{
	unsigned long long a[6];
};

struct Callable_1403BD6C0
{
	Captures8_1403BD6C0 tCapture0;        // +0x00
	Captures48_1403BD6C0 tCapture1;        // +0x08
	Callable_1403BD6C0(const Callable_1403BD6C0& tOther) : tCapture0(tOther.tCapture0), tCapture1(tOther.tCapture1) {}
};

struct FunctionImpl_1403BD6C0 : FunctionImplBase, Callable_1403BD6C0
{
	FunctionImpl_1403BD6C0(const Callable_1403BD6C0& tCallable) : Callable_1403BD6C0(static_cast<const Callable_1403BD6C0&>(tCallable)) {}
	void Invoke() override;   // 0x00000001403BD700
	void GetTypeInfo() override;   // 0x000000014007E920
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001403BD6C0
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the Destroy in slot 0 needs a marker, so it is named here with its class.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x00000001403BD6C0
FunctionImplBase* FunctionImpl_1403BD6C0::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_1403BD6C0(static_cast<const Callable_1403BD6C0&>(*this));
}
