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
	~FunctionImplBase();
	virtual void Invoke() = 0;
	virtual void GetTypeInfo() = 0;
	virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
	virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
	virtual void* GetCallable() = 0;
};

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Text_1411023D0
{
	const char* pData;
	unsigned long long nSize;
	char aRest[0x30 - 0x10];
	Text_1411023D0(const Text_1411023D0& o) { sub_000000014005CDA0(this, o.pData, o.nSize); }
};

struct Callable_1411023D0
{
	unsigned long long n0;   // +0x00
	Text_1411023D0 t1;   // +0x08
	unsigned long long n2;   // +0x38
	Callable_1411023D0(const Callable_1411023D0& o) : n0(o.n0), t1(o.t1), n2(o.n2) {}
};

struct FunctionImpl_1411023D0 : FunctionImplBase, Callable_1411023D0
{
	FunctionImpl_1411023D0(const Callable_1411023D0& tCallable) : Callable_1411023D0(static_cast<const Callable_1411023D0&>(tCallable)) {}
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x00000001410ECDD0
	void GetTypeInfo() override;   // 0x000000014016FC70
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x00000001411023D0
	void* GetCallable() override;   // 0x000000014005F300
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* FunctionImpl_1411023D0::Destroy(unsigned int nFlags);   // 0x0000000141102D60
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// 0x00000001411023D0
FunctionImplBase* FunctionImpl_1411023D0::CopyTo(FunctionStorage& tWhere) const
{
	return ::new (&tWhere) FunctionImpl_1411023D0(static_cast<const Callable_1411023D0&>(*this));
}
