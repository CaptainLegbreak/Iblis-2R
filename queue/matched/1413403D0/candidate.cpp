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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}


extern const char g_00000001417555D0[];   // 0x00000001417555D0

// The first part of the shared state: its vtable slot and first pointer.
struct SharedBase_1413403D0
{
    const void* pVtbl;                  // 0x00
    void* pFirst;                       // 0x08

    SharedBase_1413403D0() : pFirst(0) {}
};

// Sets the shared state's vtable once its first part is built.
struct SharedTyped_1413403D0 : SharedBase_1413403D0
{
    SharedTyped_1413403D0()
    {
        pVtbl = g_00000001417555D0;
    }
};

// Reference-counted state the owner creates and holds.
struct Shared_1413403D0 : SharedTyped_1413403D0
{
    Shared_1413403D0() : pSecond(0), nRefs(0), bFlag(false) {}

    void* pSecond;                      // 0x10
    int nRefs;                          // 0x18
    bool bFlag;                         // 0x1C
};

// The base the owner is built on.
class OwnerBase_1413403D0
{
public:
    OwnerBase_1413403D0();   // 0x00000001413415F0

    char aUnknown00[0xA0];
};

// An object that creates a shared state on construction and holds one reference to it.
class Owner_1413403D0 : public OwnerBase_1413403D0
{
public:
    Owner_1413403D0();

    Shared_1413403D0* pShared;          // 0xA0
};

// Builds the base, then creates the shared state with one reference.
// 0x00000001413403D0
Owner_1413403D0::Owner_1413403D0()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    pShared = 0;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
        g_0000000141F2E780 = pAllocator;
    }
    void* pMemory = pAllocator->Allocate(sizeof(Shared_1413403D0), 0x10);
    pShared = pMemory ? new (pMemory) Shared_1413403D0() : 0;
    ++pShared->nRefs;
}
