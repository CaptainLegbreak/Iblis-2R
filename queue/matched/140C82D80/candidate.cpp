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

extern const char g_0000000141750688[];   // 0x0000000141750688

struct Child_140C82D80
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    bool b3C;                               // 0x3C
    bool b3D;                               // 0x3D
    bool b3E;                               // 0x3E
    bool b3F;                               // 0x3F
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    unsigned char a78[4];                   // 0x78
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

inline Child_140C82D80* Construct(void* pMemory)
{
    Child_140C82D80* pMessage = static_cast<Child_140C82D80*>(pMemory);
    pMessage->pVtbl = g_0000000141750688;
    pMessage->pMetadata = nullptr;
    pMessage->n14 = 0;
    pMessage->n18 = 0;
    pMessage->n1C = 0;
    pMessage->n20 = 0;
    pMessage->n24 = 0;
    pMessage->n28 = 0;
    pMessage->b3C = false;
    pMessage->b3D = false;
    pMessage->b3E = false;
    pMessage->b3F = false;
    pMessage->n2C = 0;
    pMessage->n30 = 0;
    pMessage->n34 = 0;
    pMessage->n38 = 0;
    pMessage->p40 = nullptr;
    pMessage->p48 = nullptr;
    pMessage->p50 = nullptr;
    pMessage->p58 = nullptr;
    pMessage->p60 = nullptr;
    pMessage->p68 = nullptr;
    pMessage->p70 = nullptr;
    for (int i = 0; i < 4; ++i)
        pMessage->a78[i] = 0;
    pMessage->nHasBits = 0;
    return pMessage;
}

struct Message_140C82D80
{
    char aPad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aPad14[0x38 - 0x14];
    Child_140C82D80* pChild;                // 0x38

    Child_140C82D80* MutableChild();
};

// Sets the child's has-bit and returns the child message, creating an empty one from the default allocator first.
// 0x0000000140C82D80
Child_140C82D80* Message_140C82D80::MutableChild()
{
    nHasBits |= 0x10;
    if (!pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x80, 0x10);
        pChild = pMemory ? Construct(pMemory) : nullptr;
    }
    return pChild;
}
