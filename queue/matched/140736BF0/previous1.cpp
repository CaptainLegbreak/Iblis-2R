// 0x0000000140736BF0: allocates and default-constructs a small generated message (0x48 bytes).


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

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern void* g_000000014174D7C8[];   // 0x000000014174D7C8

struct Message_140736BF0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    int n38;                                // 0x38
    void* p40;                              // 0x40

    Message_140736BF0() : pVtbl(g_000000014174D7C8), pMetadata(0)
    {
        p28 = 0;
        p30 = 0;
        n38 = 0;
        p10 = 0;
        p18 = 0;
        p20 = 0;
        p40 = 0;
    }
};

// 0x0000000140736BF0
Message_140736BF0* sub_0000000140736BF0()
{
    return new (GetAllocator()->Alloc(0x48, 0x10)) Message_140736BF0();
}
