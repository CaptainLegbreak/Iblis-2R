// blz::function's CopyTo: copies the implementation object into the destination's inline storage. The callable is a base
// of the implementation, so its captures are copied between the two vtable stores. CopyTo and MoveTo share this code.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

struct Captures16_141068930
{
	unsigned long long a[2];
};

struct Callable_141068930
{
	Captures16_141068930 tCapture0;        // +0x00
	Callable_141068930(const Callable_141068930& tOther) : tCapture0(tOther.tCapture0) {}
};

struct FunctionImpl_141068930 : FunctionImplBase, Callable_141068930
{
	FunctionImpl_141068930(const Callable_141068930& tCallable) : Callable_141068930(static_cast<const Callable_141068930&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000141068950
	void GetTypeInfo() override;   // 0x000000014005F0C0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141068930
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* FunctionImpl_141068930::Destroy(unsigned int nFlags);   // 0x000000014005F160
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C

// 0x0000000141068930
FunctionImplBase* FunctionImpl_141068930::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_141068930(static_cast<const Callable_141068930&>(*this));
}
