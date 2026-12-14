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

extern void* g_00000001417E05C0[];   // 0x00000001417E05C0

struct Object_14121DB90
{
    void** pVtbl;       // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20
    void* p28;          // 0x28
    void* p30;          // 0x30
    void* p38;          // 0x38
    void* p40;          // 0x40
    void* p48;          // 0x48
    int n50;            // 0x50
};

inline Object_14121DB90* Construct_14121DB90(Object_14121DB90* p)
{
    p->pVtbl = g_00000001417E05C0;
    p->p08 = nullptr;
    p->p30 = nullptr;
    p->p38 = nullptr;
    p->p40 = nullptr;
    p->p48 = nullptr;
    p->n50 = 0;
    p->p10 = nullptr;
    p->p18 = nullptr;
    p->p20 = nullptr;
    p->p28 = nullptr;
    return p;
}

// Allocates a 0x58-byte object from the default allocator and constructs it empty.
// 0x000000014121DB90
Object_14121DB90* sub_000000014121DB90()
{
    Object_14121DB90* p = (Object_14121DB90*)GetAllocator()->Allocate(0x58, 0x10);
    return p ? Construct_14121DB90(p) : nullptr;
}
