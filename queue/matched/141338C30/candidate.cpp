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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_0000000141719960[];   // 0x0000000141719960

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct String_141338C30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[0x10];
    String_141338C30() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }
};

struct Base_141338C30
{
    const void* pVtbl;              // 0x00
    Base_141338C30() { pVtbl = (char*)g_0000000141719960; }
};

struct Object_141338C30 : Base_141338C30
{
    String_141338C30 tName;         // 0x08
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    void* p50;                      // 0x50

    Object_141338C30()
    {
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Allocates and constructs a new object.
// 0x0000000141338C30
Object_141338C30* sub_0000000141338C30()
{
    return new (GetAllocator()->Allocate(sizeof(Object_141338C30), 0x10)) Object_141338C30;
}
