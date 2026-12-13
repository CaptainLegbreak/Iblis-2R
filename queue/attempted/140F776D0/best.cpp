typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
extern void* g_00000001417B1AF0[];   // 0x00000001417B1AF0

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Base_140F776D0
{
    Base_140F776D0();   // 0x0000000140F77360

    void** pVtbl;                               // 0x00
};

struct Object_140F776D0 : Base_140F776D0
{
    Object_140F776D0()
    {
        n08 = 0;
        n0C = 0;
        n18 = 0;
        n10 = 0;
        w14 = 0;
        p38 = 0;
        p40 = 0;
        p48 = 0;
        p50 = 0;
        p60 = 0;
        p68 = 0;
        p70 = 0;
        p78 = 0;
        pVtbl = g_00000001417B1AF0;
    }

    int n08;                                    // 0x08
    int n0C;                                    // 0x0C
    int n10;                                    // 0x10
    short w14;                                  // 0x14
    int n18;                                    // 0x18
    char unk0x1C[0x38 - 0x1C];
    void* p38;                                  // 0x38
    void* p40;                                  // 0x40
    void* p48;                                  // 0x48
    void* p50;                                  // 0x50
    char unk0x58[0x60 - 0x58];
    void* p60;                                  // 0x60
    void* p68;                                  // 0x68
    void* p70;                                  // 0x70
    void* p78;                                  // 0x78
};

// Allocates the object through the allocation hook (or the default allocator) and constructs it.
// 0x0000000140F776D0
Object_140F776D0* sub_0000000140F776D0()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x80, 8, 0) : sub_00000001407E2F70(0x80, 8, 0);
    return pMemory ? new (pMemory) Object_140F776D0() : 0;
}
