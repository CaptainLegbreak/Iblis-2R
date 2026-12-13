struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
extern char g_00000001417EED60[];   // 0x00000001417EED60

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

struct Object_141294540
{
    const void* pVtbl;       // 0x00
    void* p08;               // 0x08
    void* p10;               // 0x10
    bool b18;                // 0x18

    Object_141294540() : p08(nullptr), p10(nullptr), b18(false) { pVtbl = g_00000001417EED60; }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Creates an empty object (0x20 bytes, 16-byte aligned) from the default allocator; null when it fails.
// 0x0000000141294540
Object_141294540* sub_0000000141294540()
{
    return new (GetAllocator()->Allocate(0x20, 0x10)) Object_141294540;
}
