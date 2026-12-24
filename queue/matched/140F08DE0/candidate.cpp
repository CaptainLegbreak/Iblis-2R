#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
struct Object_140F09D40
{
    Object_140F09D40();   // 0x0000000140F09D40
};

// 0x0000000140F08DE0
void* sub_0000000140F08DE0()
{
    void* pMemory;
    if (g_0000000141CF8060)
    {
        pMemory = g_0000000141CF8060(0x180, 8, 0);
    }
    else
    {
        pMemory = sub_0000000140771E50(0x180, 8, 0);
    }
    if (pMemory)
    {
        return ((void*)new (pMemory) Object_140F09D40());
    }
    return nullptr;
}
