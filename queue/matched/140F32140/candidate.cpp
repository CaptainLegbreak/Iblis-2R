#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
struct Object_140F32640
{
    Object_140F32640();   // 0x0000000140F32640
};

// 0x0000000140F32140
void* sub_0000000140F32140()
{
    void* pMemory;
    if (g_0000000141CF8060)
    {
        pMemory = g_0000000141CF8060(0x70, 8, 0);
    }
    else
    {
        pMemory = sub_0000000140771E50(0x70, 8, 0);
    }
    if (pMemory)
    {
        return ((void*)new (pMemory) Object_140F32640());
    }
    return nullptr;
}
