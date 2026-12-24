// Creates an empty object: allocates 0x38 bytes (16-byte aligned) from the allocator, sets its vtable and clears its fields.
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

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_0000000141701A28[];   // 0x0000000141701A28

struct Object_14120C7D0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    bool b20;                               // 0x20
    char unk0x21[0x30 - 0x21];
    int n30;                                // 0x30
    char unk0x34[0x38 - 0x34];
    Object_14120C7D0()
    {
        pVtbl = g_0000000141701A28;
        p08 = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        b20 = false;
        n30 = 0;
    }
};

// 0x000000014120C7D0
Object_14120C7D0* sub_000000014120C7D0()
{
    return new (GetAllocator()->Allocate(sizeof(Object_14120C7D0), 16)) Object_14120C7D0();
}
