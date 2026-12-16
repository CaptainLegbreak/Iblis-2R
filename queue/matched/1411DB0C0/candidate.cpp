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

extern const char g_00000001417D5930[];   // 0x00000001417D5930

struct Message_1411DB0C0
{
    const void* pVtbl;              // 0x00
    void* pMetadata;                // 0x08
    unsigned long long n10;         // 0x10
    unsigned long long n18;         // 0x18
    unsigned long long n20;         // 0x20
    unsigned long long n28;         // 0x28
    unsigned int n30;               // 0x30
    unsigned long long n38;         // 0x38
    unsigned long long n40;         // 0x40
    unsigned long long n48;         // 0x48
    unsigned int n50;               // 0x50
};

inline Message_1411DB0C0* Construct_1411DB0C0(void* pMemory)
{
    Message_1411DB0C0* p = static_cast<Message_1411DB0C0*>(pMemory);
    p->pVtbl = g_00000001417D5930;
    p->pMetadata = 0;
    p->n20 = 0;
    p->n28 = 0;
    p->n30 = 0;
    p->n10 = 0;
    p->n18 = 0;
    p->n50 = 0;
    p->n38 = 0;
    p->n40 = 0;
    p->n48 = 0;
    return p;
}

// 0x00000001411DB0C0
Message_1411DB0C0* sub_00000001411DB0C0()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    return pMemory ? Construct_1411DB0C0(pMemory) : nullptr;
}
