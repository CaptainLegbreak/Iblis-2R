typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}


extern const char g_00000001416684A0[];   // 0x00000001416684A0

// The first part of the shared state: its vtable slot and first pointer.
struct SharedBase_1412B9930
{
    const void* pVtbl;                  // 0x00
    void* pFirst;                       // 0x08

    SharedBase_1412B9930() : pFirst(0) {}
};

// Sets the shared state's vtable once its first part is built.
struct SharedTyped_1412B9930 : SharedBase_1412B9930
{
    SharedTyped_1412B9930()
    {
        pVtbl = g_00000001416684A0;
    }
};

// Reference-counted state the owner creates and holds.
struct Shared_1412B9930 : SharedTyped_1412B9930
{
    Shared_1412B9930() : pSecond(0), nRefs(0), bFlag(false) {}

    void* pSecond;                      // 0x10
    int nRefs;                          // 0x18
    bool bFlag;                         // 0x1C
};

// The base the owner is built on.
class OwnerBase_1412B9930
{
public:
    OwnerBase_1412B9930();   // 0x00000001412BAB50

    char aUnknown00[0xA0];
};

// An object that creates a shared state on construction and holds one reference to it.
class Owner_1412B9930 : public OwnerBase_1412B9930
{
public:
    Owner_1412B9930();

    Shared_1412B9930* pShared;          // 0xA0
};

// Builds the base, then creates the shared state with one reference.
// 0x00000001412B9930
Owner_1412B9930::Owner_1412B9930()
{
    IAllocator* pAllocator = g_pAllocator;
    pShared = 0;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        g_pAllocator = pAllocator;
    }
    void* pMemory = pAllocator->Allocate(sizeof(Shared_1412B9930), 0x10);
    pShared = pMemory ? new (pMemory) Shared_1412B9930() : 0;
    ++pShared->nRefs;
}
