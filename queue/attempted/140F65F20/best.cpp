// Allocates an object through the allocation hook (or the default allocator) and constructs it.
typedef void* (*AllocHook_140F65F20)(unsigned long long nSize, unsigned long long nAlign, unsigned int nFlags);
extern AllocHook_140F65F20 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, unsigned int nFlags);   // 0x00000001407E2F70
void* sub_0000000140F664A0(void* pObject);   // 0x0000000140F664A0

// 0x0000000140F65F20
void* sub_0000000140F65F20()
{
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0xB0, 8, 0) : sub_00000001407E2F70(0xB0, 8, 0);
    if (pMemory)
        return sub_0000000140F664A0(pMemory);
    return nullptr;
}
