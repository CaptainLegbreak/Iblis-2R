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

struct Captures8_14107DEE0
{
	unsigned long long a[1];
};

struct Captures24_14107DEE0
{
	unsigned long long a[3];
};

struct Callable_14107DEE0
{
	Captures8_14107DEE0 tCapture0;        // +0x00
	Captures24_14107DEE0 tCapture1;        // +0x08
	Callable_14107DEE0(const Callable_14107DEE0& tOther) : tCapture0(tOther.tCapture0), tCapture1(tOther.tCapture1) {}
};

struct FunctionImpl_14107DEE0 : FunctionImplBase, Callable_14107DEE0
{
	FunctionImpl_14107DEE0(const Callable_14107DEE0& tCallable) : Callable_14107DEE0(static_cast<const Callable_14107DEE0&>(tCallable)) {}
	void Invoke() override;   // 0x000000014107DF20
	void GetTypeInfo() override;   // 0x0000000140066FD0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014107DEE0
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the Destroy in slot 0 needs a marker, so it is named here with its class.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x000000014107DEE0
FunctionImplBase* FunctionImpl_14107DEE0::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_14107DEE0(static_cast<const Callable_14107DEE0&>(*this));
}
