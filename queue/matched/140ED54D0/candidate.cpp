// Allocates an object through the allocation hook, or the default allocator when none is set, and constructs it.
#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50
struct Object_140ED6A40
{
    Object_140ED6A40();   // 0x0000000140ED6A40
};

// 0x0000000140ED54D0
void* sub_0000000140ED54D0()
{
    void* pObject;
    if (g_0000000141CF8060)
        pObject = g_0000000141CF8060(0x118, 8, 0);
    else
        pObject = sub_0000000140771E50(0x118, 8, 0);
    if (pObject)
        return ((void*)new (pObject) Object_140ED6A40());
    return nullptr;
}
