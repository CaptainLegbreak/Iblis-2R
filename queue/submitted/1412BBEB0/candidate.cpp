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


// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

extern void* g_00000001417F5080[];   // 0x00000001417F5080

struct Object_1412BBEB0
{
    void** pVtbl;
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    void* p28;                      // 0x28
    int n30;                        // 0x30

    Object_1412BBEB0()
    {
        pVtbl = g_00000001417F5080;
        p08 = 0;
        p20 = 0;
        p28 = 0;
        n30 = 0;
        p10 = 0;
        p18 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) throw() { return pWhere; }

// Allocates a 0x38 byte object through the default allocator and constructs it.
// 0x00000001412BBEB0
Object_1412BBEB0* sub_00000001412BBEB0()
{
    return new (GetAllocator()->Alloc(0x38, 16)) Object_1412BBEB0();
}
