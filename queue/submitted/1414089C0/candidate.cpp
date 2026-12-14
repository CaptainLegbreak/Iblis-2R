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


extern const char g_00000001417FF2E0[];   // 0x00000001417FF2E0

struct String_1414089C0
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
struct Object_1414089C0
{
    const void* pVtbl;                  // 0x00
    String_1414089C0 tName;             // 0x08
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    int n48;                            // 0x48
    int n4C;                            // 0x4C
    int n50;                            // 0x50

    Object_1414089C0()
    {
        pVtbl = g_00000001417FF2E0;
        tName.Init();
        p38 = 0;
        p40 = 0;
        n48 = 0;
        p30 = 0;
        n50 = 0;
    }
};

// 0x00000001414089C0
Object_1414089C0* sub_00000001414089C0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_1414089C0), 0x10);
    return pMemory ? new(pMemory) Object_1414089C0() : 0;
}
