class Iface {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void Release(int n);
};
extern Iface* g_0000000141EDB208;   // 0x0000000141EDB208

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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

Iface* sub_0000000140238290(void* pMemory);   // 0x0000000140238290

// Returns the singleton (0x1F0 bytes), creating it from the default allocator on first use.
// 0x00000001402381F0
Iface* sub_00000001402381F0()
{
    if (!g_0000000141EDB208)
    {
        void* pMemory = GetAllocator()->Alloc(0x1F0, 0x10);
        g_0000000141EDB208 = pMemory ? sub_0000000140238290(pMemory) : nullptr;
    }
    return g_0000000141EDB208;
}
