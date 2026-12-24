#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
struct Object_140FC4770
{
    Object_140FC4770();   // 0x0000000140FC4770
};

// 0x0000000140FC40A0
void* sub_0000000140FC40A0()
{
    void* pMemory;
    if (g_0000000141CF8060)
    {
        pMemory = g_0000000141CF8060(0x78, 8, 0);
    }
    else
    {
        pMemory = sub_0000000140771E50(0x78, 8, 0);
    }
    if (pMemory)
    {
        return ((void*)new (pMemory) Object_140FC4770());
    }
    return nullptr;
}
