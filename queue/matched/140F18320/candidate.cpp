// Allocates an object through the allocation hook, or the default allocator when none is set, and constructs it.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50
void* Object_140F18BA0(void* pObject);   // 0x0000000140F18BA0
// iblis: differs the constructor is called here only through this pointer-argument ABI

// 0x0000000140F18320
void* sub_0000000140F18320()
{
    void* pObject;
    if (g_0000000141CF8060)
        pObject = g_0000000141CF8060(0x158, 8, 0);
    else
        pObject = sub_0000000140771E50(0x158, 8, 0);
    if (pObject)
        return Object_140F18BA0(pObject);
    return nullptr;
}
