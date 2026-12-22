struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

extern void* g_0000000141798A00[];   // 0x0000000141798A00

struct StringView_140D10360
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// The entry's name: a string with a 16-byte inline buffer, built from a view.
struct String_140D10360
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    void* aBuffer0;                         // 0x18
    void* aBuffer1;                         // 0x20

    explicit String_140D10360(const StringView_140D10360* pView)
    {
        sub_000000014005CDA0(this, pView->pData, pView->nSize);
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

struct EmptyFunctionImpl_141798A38 : FunctionImplBase
{
	void* Destroy(unsigned int nFlags) override;
	void Invoke() override;   // 0x000000014005F410
	void GetTypeInfo() override;   // 0x000000014006C580
	FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140CE9B40
	FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140CE9B40
	void* GetCallable() override;   // 0x000000014005F300
};

// non-original: the Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers
{
	friend void* FunctionImplBase::Destroy(unsigned int nFlags);   // 0x000000014005F380
	friend void* EmptyFunctionImpl_141798A38::Destroy(unsigned int nFlags);   // 0x000000014005F380
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

// A callable's 0x28-byte storage, starting out holding the empty implementation.
struct Function_140D10360
{
    unsigned long long aStorage[5];

    Function_140D10360() { ::new (this) EmptyFunctionImpl_141798A38(); }
};

struct Entry_140D10360
{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    String_140D10360 tName;                 // 0x18
    Function_140D10360 tOnFirst;            // 0x40
    Function_140D10360 tOnSecond;           // 0x68
    bool bDone;                             // 0x90

    Entry_140D10360(void* pFirstValue, void* pSecondValue, const StringView_140D10360* pName)
        : pVtbl(g_0000000141798A00), pFirst(pFirstValue), pSecond(pSecondValue), tName(pName), bDone(false)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140D10360;
void sub_0000000140D10150(Owner_140D10360* pOwner, Entry_140D10360* pEntry);   // 0x0000000140D10150

// Makes a 0x98-byte entry (the two values, a copy of the name, two empty callables) and hands it to the owner.
// 0x0000000140D10360
void sub_0000000140D10360(Owner_140D10360* pOwner, void* pFirst, void* pSecond, const StringView_140D10360* pName)
{
    Entry_140D10360* pEntry = new Entry_140D10360(pFirst, pSecond, pName);
    sub_0000000140D10150(pOwner, pEntry);
}
