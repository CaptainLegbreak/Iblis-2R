struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern void* g_00000001417DF830[];   // 0x00000001417DF830

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_1412155E0
{
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Alloc(nSize, 16); }

    Object_1412155E0() : pVtbl(g_00000001417DF830), p8(nullptr), p10(nullptr), p18(nullptr) {}

    void** pVtbl;
    void* p8;
    void* p10;
    void* p18;
};

// 0x00000001412155E0
Object_1412155E0* sub_00000001412155E0()
{
    Object_1412155E0* pObject = new Object_1412155E0;
    return pObject;
}
