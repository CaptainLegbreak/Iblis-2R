// Allocates an object through the allocation hook (or the default allocator) and constructs it.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
void* Object_140EE48D0(void* pObject);   // 0x0000000140EE48D0
// iblis: differs the constructor returns the object it was given, and this caller returns it

// 0x0000000140EE3150
void* sub_0000000140EE3150()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x130, 8, 0) : sub_0000000140771E50(0x130, 8, 0);
    if (pMemory)
        return Object_140EE48D0(pMemory);
    return nullptr;
}
