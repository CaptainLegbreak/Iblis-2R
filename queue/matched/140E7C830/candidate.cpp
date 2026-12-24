// Allocates an object through the allocation hook, or the default allocator when none is set, and constructs it.
#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50
struct Object_140E7E600
{
    Object_140E7E600();   // 0x0000000140E7E600
};

// 0x0000000140E7C830
void* sub_0000000140E7C830()
{
    void* pObject;
    if (g_0000000141CF8060)
        pObject = g_0000000141CF8060(0x170, 8, 0);
    else
        pObject = sub_0000000140771E50(0x170, 8, 0);
    if (pObject)
        return ((void*)new (pObject) Object_140E7E600());
    return nullptr;
}
