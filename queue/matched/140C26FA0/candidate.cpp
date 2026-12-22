// make_shared for a client request object: one allocation holds the counts and the object, which is value-initialised
// (cleared, then given its member initialisers: a timeout of 45 seconds and nothing else).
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

template <class T> struct Ref_140C26FA0
{
    T* pObject;
    void* pRep;
    Ref_140C26FA0() : pObject(nullptr), pRep(nullptr) {}
};

// A plain pointer member that is cleared with {}.
struct Pointer_140C26FA0
{
    void* p;
};

// Slot 0 stands for the compiler's deleting destructor.
struct Base_140C26FA0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    Ref_140C26FA0<void> tOwner;            // 0x08
    int nState = 0;                       // 0x18
    long long nTimeout = 45000000000ll;   // 0x20
    Pointer_140C26FA0 pLast{};                  // 0x28
};

struct Object_140C26FA0 : Base_140C26FA0
{
    virtual void* Destroy(unsigned int nFlags) override;   // 0x0000000140C24670
    virtual void Slot1() override;   // 0x000000014005F410
    virtual void Slot2() override;   // 0x0000000140C70640
    virtual void Slot3() override;   // 0x0000000140C706A0
    virtual void Slot4() override;   // 0x00000001400A8580
    Ref_140C26FA0<void> tFirst;           // 0x30
    void* p40 = nullptr;                  // 0x40
    bool b48 = false;                     // 0x48
    alignas(8) int n50 = 0;                      // 0x50
};

// iblis: __declspec(novtable): its constructor leaves the vtable pointer to the block
struct __declspec(novtable) RefCount_140C26FA0
{
    virtual void* Destroy(unsigned int nFlags);   // 0x00000001400784A0
    virtual void* GetDeleter();                   // 0x0000000140087430
    virtual void DestroyObject();                 // 0x0000000140C27740
    virtual void DeleteThis();                    // 0x0000000140087400
    volatile long nUses = 1;                      // 0x08
    volatile long nWeaks = 1;                     // 0x0C
};

struct Block_140C26FA0 : RefCount_140C26FA0
{
    Object_140C26FA0 tObject;                           // 0x10
    Block_140C26FA0() : tObject() { }
};

struct Shared_140C26FA0 { Object_140C26FA0* pObject; Block_140C26FA0* pRep; };

// 0x0000000140C26FA0
Shared_140C26FA0 sub_0000000140C26FA0()
{
    Block_140C26FA0* pRep = new (GetAllocator()->Allocate(0x68, 0x10)) Block_140C26FA0;
    return { &pRep->tObject, pRep };
}
