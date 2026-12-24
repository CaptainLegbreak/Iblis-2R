typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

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


extern const char g_000000014171BAB8[];   // 0x000000014171BAB8

struct String_141359A10
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x10];                 // 0x18

    void Init()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000full;
        pData[0] = 0;
    }
};

// An object with a vtable, an empty short string and zeroed fields.
struct Object_141359A10
{
    const void* pVtbl;                  // 0x00
    String_141359A10 tName;             // 0x08
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    int n48;                            // 0x48
    int n4C;                            // 0x4C
    int n50;                            // 0x50

    Object_141359A10()
    {
        pVtbl = g_000000014171BAB8;
        tName.Init();
        p38 = 0;
        p40 = 0;
        n48 = 0;
        p30 = 0;
        n50 = 0;
    }
};

// 0x0000000141359A10
Object_141359A10* sub_0000000141359A10()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_141359A10), 0x10);
    return pMemory ? new(pMemory) Object_141359A10() : 0;
}
