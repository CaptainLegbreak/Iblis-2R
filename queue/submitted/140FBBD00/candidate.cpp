// Allocates an object through the allocation hook (or the default allocator) and constructs it.
typedef void* (*AllocHook_140FBBD00)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140FBBD00 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
void* sub_0000000140FBC300(void* pObject);   // 0x0000000140FBC300
// iblis: differs the constructor returns the object it was given, and this caller returns it

// 0x0000000140FBBD00
void* sub_0000000140FBBD00()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x1D0, 8, 0) : sub_00000001407E2F70(0x1D0, 8, 0);
    if (pMemory)
        return sub_0000000140FBC300(pMemory);
    return nullptr;
}
