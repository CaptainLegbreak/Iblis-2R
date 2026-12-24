class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void Release(int n);
};
extern Iface* g_0000000141DEBFA0;   // 0x0000000141DEBFA0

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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

Iface* sub_00000001401F35E0(void* pMemory);   // 0x00000001401F35E0

// Returns the singleton (0x1F0 bytes), creating it from the default allocator on first use.
// 0x00000001401F3540
Iface* sub_00000001401F3540()
{
    if (!g_0000000141DEBFA0)
    {
        void* pMemory = GetAllocator()->Alloc(0x1F0, 0x10);
        g_0000000141DEBFA0 = pMemory ? sub_00000001401F35E0(pMemory) : nullptr;
    }
    return g_0000000141DEBFA0;
}
