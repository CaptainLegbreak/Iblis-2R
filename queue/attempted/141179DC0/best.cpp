// Creates an empty object: allocates 0x20 bytes (16-byte aligned) from the allocator, sets its vtable and clears its three pointers.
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

inline void* operator new(unsigned long long nSize, IAllocator* pAllocator)
{
    return pAllocator->Allocate(nSize, 16);
}

struct Base_141179DC0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08

    Base_141179DC0() : p08(nullptr) {}
};

struct Object_141179DC0 : Base_141179DC0
{
    void* p10;                              // 0x10
    void* p18;                              // 0x18

    Object_141179DC0();
};
extern const char g_00000001417CC018[];   // 0x00000001417CC018

inline Object_141179DC0::Object_141179DC0()
{
    pVtbl = g_00000001417CC018;
    p10 = nullptr;
    p18 = nullptr;
}

// 0x0000000141179DC0
Object_141179DC0* sub_0000000141179DC0()
{
    return new (GetAllocator()) Object_141179DC0();
}
