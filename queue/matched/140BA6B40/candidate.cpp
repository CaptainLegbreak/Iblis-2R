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

struct Captures16_140BA6B40
{
	unsigned long long a[2];
};

struct Captures24_140BA6B40
{
	unsigned long long a[3];
};

struct Callable_140BA6B40
{
	Captures16_140BA6B40 tCapture0;        // +0x00
	Captures24_140BA6B40 tCapture1;        // +0x10
	Callable_140BA6B40(const Callable_140BA6B40& tOther) : tCapture0(tOther.tCapture0), tCapture1(tOther.tCapture1) {}
};

struct FunctionImpl_140BA6B40 : FunctionImplBase, Callable_140BA6B40
{
	FunctionImpl_140BA6B40(const Callable_140BA6B40& tCallable) : Callable_140BA6B40(static_cast<const Callable_140BA6B40&>(tCallable)) {}
	void Invoke() override;   // 0x0000000140BA6B80
	void GetTypeInfo() override;   // 0x000000014007E850
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140BA6B40
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the Destroy in slot 0 needs a marker, so it is named here with its class.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x0000000140BA6B40
FunctionImplBase* FunctionImpl_140BA6B40::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_140BA6B40(static_cast<const Callable_140BA6B40&>(*this));
}
