// Allocates and constructs a 0x28-byte object from the default allocator (installed on first use); null when the
// allocation fails.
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

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417E2A40[];   // 0x00000001417E2A40

struct Object_141236C40
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    unsigned char a18[8];
    unsigned char a20[4];
    bool b24;
    bool b25;
    bool b26;

    Object_141236C40() : p08(nullptr)
    {
        pVtbl = g_00000001417E2A40;
        p10 = nullptr;
        a18[0] = 0;
        a18[1] = 0;
        a18[2] = 0;
        a18[3] = 0;
        a18[4] = 0;
        a18[5] = 0;
        a18[6] = 0;
        a18[7] = 0;
        a20[0] = 0;
        a20[1] = 0;
        a20[2] = 0;
        a20[3] = 0;
        b24 = false;
        b25 = false;
        b26 = false;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// 0x0000000141236C40
Object_141236C40* sub_0000000141236C40()
{
    void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
    return pMemory ? new (pMemory) Object_141236C40() : nullptr;
}
