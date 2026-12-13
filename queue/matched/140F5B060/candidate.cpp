// Allocates an object through the allocation hook (or the default allocator) and constructs it.
typedef void* (*AllocHook_140F5B060)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F5B060 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
void* sub_0000000140F5B440(void* pObject);   // 0x0000000140F5B440
// iblis: differs the constructor returns the object it was given, and this caller returns it

// 0x0000000140F5B060
void* sub_0000000140F5B060()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xD0, 8, 0) : sub_00000001407E2F70(0xD0, 8, 0);
    if (pMemory)
        return sub_0000000140F5B440(pMemory);
    return nullptr;
}
