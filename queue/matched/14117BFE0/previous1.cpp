// Creates an empty object: allocates 0x30 bytes (16-byte aligned) from the allocator, sets its vtable and clears its fields.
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

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_00000001417CB378[];   // 0x00000001417CB378

struct Object_14117BFE0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    char unk0x28[0x30 - 0x28];

    Object_14117BFE0()
    {
        pVtbl = g_00000001417CB378;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        p10 = nullptr;
    }
};

// 0x000000014117BFE0
Object_14117BFE0* sub_000000014117BFE0()
{
    return new (GetAllocator()->Allocate(sizeof(Object_14117BFE0), 16)) Object_14117BFE0();
}
