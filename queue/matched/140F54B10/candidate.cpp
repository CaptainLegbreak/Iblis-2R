// Allocates an object through the allocation hook, or the default allocator when none is set, and constructs it.
#include <new>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70
struct Object_140F58BE0
{
    Object_140F58BE0();   // 0x0000000140F58BE0
};

// 0x0000000140F54B10
void* sub_0000000140F54B10()
{
    void* pObject;
    if (g_0000000141DE7268)
        pObject = g_0000000141DE7268(0x170, 8, 0);
    else
        pObject = sub_00000001407E2F70(0x170, 8, 0);
    if (pObject)
        return ((void*)new (pObject) Object_140F58BE0());
    return nullptr;
}
