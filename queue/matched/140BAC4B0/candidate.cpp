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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

template <class T> struct Ref_140BAC4B0
{
    T* pObject;
    void* pRep;
    Ref_140BAC4B0() : pObject(nullptr), pRep(nullptr) {}
};

// A plain pointer member that is cleared with {}.
struct Pointer_140BAC4B0
{
    void* p;
};

// Slot 0 stands for the compiler's deleting destructor.
struct Base_140BAC4B0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    Ref_140BAC4B0<void> tOwner;            // 0x08
    int nState = 0;                       // 0x18
    long long nTimeout = 45000000000ll;   // 0x20
    Pointer_140BAC4B0 pLast{};                  // 0x28
};

struct Object_140BAC4B0 : Base_140BAC4B0
{
    virtual void* Destroy(unsigned int nFlags) override;   // 0x0000000140C24410
    virtual void Slot1() override;   // 0x0000000140BF22E0
    virtual void Slot2() override;   // 0x0000000140BF84E0
    virtual void Slot3() override;   // 0x0000000140C73AA0
    virtual void Slot4() override;   // 0x00000001400979B0
    Ref_140BAC4B0<void> tFirst;           // 0x30
    void* p40 = nullptr;                  // 0x40
    bool b48 = false;                     // 0x48
    void* p50 = nullptr;                  // 0x50
    void* p58 = nullptr;                  // 0x58
    bool b60 = false;                     // 0x60
};

// iblis: __declspec(novtable): its constructor leaves the vtable pointer to the block
struct __declspec(novtable) RefCount_140BAC4B0
{
    virtual void* Destroy(unsigned int nFlags);   // 0x00000001400784A0
    virtual void* GetDeleter();                   // 0x0000000140078600
    virtual void DestroyObject();                 // 0x0000000140BAC7E0
    virtual void DeleteThis();                    // 0x00000001400785D0
    volatile long nUses = 1;                      // 0x08
    volatile long nWeaks = 1;                     // 0x0C
};

struct Block_140BAC4B0 : RefCount_140BAC4B0
{
    Object_140BAC4B0 tObject;                           // 0x10
    Block_140BAC4B0() : tObject() { }
};

struct Shared_140BAC4B0 { Object_140BAC4B0* pObject; Block_140BAC4B0* pRep; };

// 0x0000000140BAC4B0
Shared_140BAC4B0 sub_0000000140BAC4B0()
{
    Block_140BAC4B0* pRep = new (GetAllocator()->Allocate(0x78, 0x10)) Block_140BAC4B0;
    return { &pRep->tObject, pRep };
}
