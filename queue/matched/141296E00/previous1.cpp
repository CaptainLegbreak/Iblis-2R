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
extern char g_00000001417EFEE0[];   // 0x00000001417EFEE0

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

struct Child_141296E00
{
    const void* pVtbl;          // 0x00
    void* p08;                  // 0x08
    void* p10;                  // 0x10
    void* p18;                  // 0x18
    void* p20;                  // 0x20
    int n28;                    // 0x28
    char pad2C[0x4];

    Child_141296E00()
    {
        pVtbl = g_00000001417EFEE0;
        p08 = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        n28 = 0;
        p20 = nullptr;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Message_141296E00
{
    char unk0x00[0x10];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x18 - 0x14];
    Child_141296E00* pChild;                // 0x18
};

// Marks the child field present and creates it on first use.
// 0x0000000141296E00
Child_141296E00* sub_0000000141296E00(Message_141296E00* pMessage)
{
    pMessage->nHasBits |= 1;
    if (!pMessage->pChild)
        pMessage->pChild = new (GetAllocator()->Allocate(sizeof(Child_141296E00), 0x10)) Child_141296E00;
    return pMessage->pChild;
}
