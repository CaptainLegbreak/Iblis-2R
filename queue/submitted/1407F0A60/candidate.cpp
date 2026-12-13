typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
extern const char g_0000000141756170[];   // 0x0000000141756170

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Object_1407F0A60
{
    const void* pVtbl;       // 0x00
    void* aSlots[10];        // 0x08

    Object_1407F0A60()
    {
        for (int i = 0; i < 10; ++i)
            aSlots[i] = nullptr;
        pVtbl = g_0000000141756170;
    }
};

// Creates an empty object (0x58 bytes) through the allocation hook, or the default allocator when none is set.
// 0x00000001407F0A60
Object_1407F0A60* sub_00000001407F0A60()
{
    void* pMemory;
    if (g_0000000141DE7268)
        pMemory = g_0000000141DE7268(0x58, 8, 0);
    else
        pMemory = sub_00000001407E2F70(0x58, 8, 0);
    return new (pMemory) Object_1407F0A60;
}
