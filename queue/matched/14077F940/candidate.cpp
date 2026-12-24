typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
extern const char g_0000000141669048[];   // 0x0000000141669048

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Object_14077F940
{
    const void* pVtbl;       // 0x00
    void* aSlots[10];        // 0x08

    Object_14077F940()
    {
        for (int i = 0; i < 10; ++i)
            aSlots[i] = nullptr;
        pVtbl = g_0000000141669048;
    }
};

// Creates an empty object (0x58 bytes) through the allocation hook, or the default allocator when none is set.
// 0x000000014077F940
Object_14077F940* sub_000000014077F940()
{
    void* pMemory;
    if (g_0000000141CF8060)
        pMemory = g_0000000141CF8060(0x58, 8, 0);
    else
        pMemory = sub_0000000140771E50(0x58, 8, 0);
    return new (pMemory) Object_14077F940;
}
