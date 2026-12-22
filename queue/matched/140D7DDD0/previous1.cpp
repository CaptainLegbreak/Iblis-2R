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
extern const void* const g_00000001417A7340[];   // 0x00000001417A7340

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_140D7DDD0
{
    const void* const* pVtable;   // 0x00
    void* p08;                    // 0x08
    void* p10;                    // 0x10
    void* p18;                    // 0x18
    void* p20;                    // 0x20
    void* p28;                    // 0x28
    int n30;                      // 0x30
    void* p38;                    // 0x38
    void* p40;                    // 0x40
    int n48;                      // 0x48
    void* p50;                    // 0x50
    void* p58;                    // 0x58
    void* p60;                    // 0x60

    Object_140D7DDD0()
    {
        pVtable = g_00000001417A7340;
        p08 = 0;
        p20 = 0;
        p28 = 0;
        n30 = 0;
        p38 = 0;
        p40 = 0;
        n48 = 0;
        p10 = 0;
        p18 = 0;
        p50 = 0;
        p58 = 0;
        p60 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates and default-constructs a 0x68-byte object (16-byte aligned).
// 0x0000000140D7DDD0
Object_140D7DDD0* sub_0000000140D7DDD0()
{
    void* pMemory = GetAllocator()->Alloc(0x68, 0x10);
    return new (pMemory) Object_140D7DDD0;
}
