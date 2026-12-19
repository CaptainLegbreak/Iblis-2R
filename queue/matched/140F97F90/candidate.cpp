// Allocates an object through the allocation hook, or the default allocator when none is set, and constructs it.
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70
void* sub_0000000140F9A600(void* pObject);   // 0x0000000140F9A600
// iblis: differs the constructor is called here only through this pointer-argument ABI

// 0x0000000140F97F90
void* sub_0000000140F97F90()
{
    void* pObject;
    if (g_0000000141DE7268)
        pObject = g_0000000141DE7268(0x1f8, 8, 0);
    else
        pObject = sub_00000001407E2F70(0x1f8, 8, 0);
    if (pObject)
        return sub_0000000140F9A600(pObject);
    return nullptr;
}
