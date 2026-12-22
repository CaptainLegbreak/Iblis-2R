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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_00000001417EECC8[];   // 0x00000001417EECC8
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Object_1412929B0
{
    const void* pVtbl;   // 0x00
    void* pOwner;   // 0x08
    void* p10;   // 0x10
    void* p18;   // 0x18
    void* p20;   // 0x20
    void* p28;   // 0x28
    Object_1412929B0()
    {
        pVtbl = g_00000001417EECC8;
        pOwner = 0;
        p20 = 0;
        p28 = 0;
        p10 = 0;
        p18 = 0;
    }
};
// 0x00000001412929B0
Object_1412929B0* sub_00000001412929B0()
{
    void* pMemory = GetAllocator()->Alloc(0x30, 16);
    return pMemory ? new (pMemory) Object_1412929B0() : 0;
}
