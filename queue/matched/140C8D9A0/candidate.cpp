struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pThis, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0

extern void* g_00000001416AB360[];   // 0x00000001416AB360

struct StringView_140C8D9A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// The entry's name: a string with a 16-byte inline buffer, built from a view.
struct String_140C8D9A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    void* aBuffer0;                         // 0x18
    void* aBuffer1;                         // 0x20

    explicit String_140C8D9A0(const StringView_140C8D9A0* pView)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pView->pData, pView->nSize);
    }
};

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct FunctionStorage;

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

struct EmptyFunctionImpl_1416AB3C8 : FunctionImplBase
{
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000140063C80
	void GetTypeInfo() override;   // 0x0000000140066BF0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C69030
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C69030
	void* GetCallable() override;   // 0x000000014005F0E0
};

// The empty callable of the second kind; the link folded its table with the first one's.
struct EmptyFunctionImplB_1416AB3C8 : FunctionImplBase
{
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x0000000140063C80
	void GetTypeInfo() override;   // 0x0000000140066BF0
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C69030
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C69030
	void* GetCallable() override;   // 0x000000014005F0E0
};

// non-original: the Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* EmptyFunctionImpl_1416AB3C8::Destroy(unsigned int nFlags);   // 0x000000014005F160
	friend void* EmptyFunctionImplB_1416AB3C8::Destroy(unsigned int nFlags);   // 0x000000014005F160
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A callable's 0x28-byte storage, starting out holding the empty implementation.
template <class Impl>
struct Function_140C8D9A0
{
    unsigned long long aStorage[5];

    Function_140C8D9A0() { ::new (this) Impl(); }
};

struct Binding_140C8D790
{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    String_140C8D9A0 tName;                 // 0x18
    Function_140C8D9A0<EmptyFunctionImpl_1416AB3C8> tOnFirst;     // 0x40
    Function_140C8D9A0<EmptyFunctionImplB_1416AB3C8> tOnSecond;   // 0x68
    bool bDone;                             // 0x90

    Binding_140C8D790(void* pFirstValue, void* pSecondValue, const StringView_140C8D9A0* pName)
        : pVtbl(g_00000001416AB360), pFirst(pFirstValue), pSecond(pSecondValue), tName(pName), bDone(false)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// The first value, handed over as one pointer by value.
struct ValueRef_140C8D9A0
{
    void* p;                                // 0x00
};

struct Panel_140C8D790;
Binding_140C8D790* sub_0000000140C8D790(Panel_140C8D790* pOwner, Binding_140C8D790* pEntry);   // 0x0000000140C8D790

// Makes a 0x98-byte entry (the two values, a copy of the name, two empty callables) and hands it to the owner.
// 0x0000000140C8D9A0
void sub_0000000140C8D9A0(Panel_140C8D790* pOwner, ValueRef_140C8D9A0 tFirst, void* pSecond, const StringView_140C8D9A0* pName)
{
    void* const pFirst = tFirst.p;
    Binding_140C8D790* pEntry = new Binding_140C8D790(pFirst, pSecond, pName);
    sub_0000000140C8D790(pOwner, pEntry);
}
