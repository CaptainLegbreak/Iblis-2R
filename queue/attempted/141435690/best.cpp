typedef void* (*sub_0000000140AEDEC0_AllocFn)(void* pContext, unsigned long long nSize);
extern sub_0000000140AEDEC0_AllocFn g_0000000141F68440;   // 0x0000000141F68440
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8

void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

void* sub_0000000141434100(void* pBlock, unsigned long long nSize);   // 0x0000000141434100

inline void* Alloc_141435690(unsigned long long nSize)
{
    if (nSize)
    {
        if (g_0000000141F68440)
            return g_0000000141F68440(g_0000000141F68450, nSize);
        return sub_0000000141585E48(nSize);
    }
    return (void*)g_00000001416EC0E8;
}

// Makes sure the length-prefixed buffer holds nSize bytes, growing it with 8 bytes of slack; returns its data.
// 0x0000000141435690
char* sub_0000000141435690(int** ppBuffer, int nSize)
{
    if (*ppBuffer)
    {
        if (**ppBuffer >= nSize)
            return (char*)(*ppBuffer + 1);
        *ppBuffer = (int*)sub_0000000141434100(*ppBuffer, (long long)nSize + 12);
    }
    else
    {
        *ppBuffer = (int*)Alloc_141435690((long long)(nSize + 8) + 4);
    }
    if (!*ppBuffer)
        return nullptr;
    **ppBuffer = nSize + 8;
    return (char*)(*ppBuffer + 1);
}
