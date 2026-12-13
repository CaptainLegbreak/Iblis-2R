// Allocates a 0x20-byte object (16-byte aligned) from the default allocator and constructs it: vtable 1417CE9C0, three
// null pointer members. Returns null when the allocation fails.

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

// The inlined operator new's allocator lookup: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417CE9C0[];   // 0x00000001417CE9C0

struct Object_1411A1EC0
{
    const void* pVtbl;      // +0x00
    void* p08;              // +0x08
    void* p10;              // +0x10
    void* p18;              // +0x18

    Object_1411A1EC0()
        : pVtbl(g_00000001417CE9C0), p08(nullptr), p10(nullptr), p18(nullptr)
    {
    }

    static void* operator new(unsigned long long nSize) throw()
    {
        return GetAllocator()->Alloc(nSize, 0x10);
    }
};

// 0x00000001411A1EC0
Object_1411A1EC0* sub_00000001411A1EC0()
{
    return new Object_1411A1EC0();
}
