typedef unsigned long long size_t;

[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern void* g_00000001417ED730[];   // 0x00000001417ED730

struct Object_00000001412879C0
{
    void* pVtbl;                            // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18

    Object_00000001412879C0() : pVtbl(g_00000001417ED730)
    {
        p08 = nullptr;
        n14 = 0;
        n18 = 0;
        n10 = 0;
    }
};

// Creates a 0x20-byte object (vtable 0x1417ED730, the rest cleared) from the global allocator.
// 0x00000001412879C0
Object_00000001412879C0* sub_00000001412879C0()
{
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    Object_00000001412879C0* pObject = nullptr;
    if (pMemory)
        pObject = new (pMemory) Object_00000001412879C0();
    return pObject;
}
