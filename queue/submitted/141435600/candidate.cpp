typedef void* (*sub_0000000140AEDEC0_AllocFn)(void* pContext, unsigned long long nSize);
extern sub_0000000140AEDEC0_AllocFn g_0000000141F68440;   // 0x0000000141F68440
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern const char g_00000001416EC0E8[];   // 0x00000001416EC0E8

void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)

inline void* Alloc_141435600(unsigned long long nSize)
{
    if (nSize)
    {
        if (g_0000000141F68440)
            return g_0000000141F68440(g_0000000141F68450, nSize);
        return sub_0000000141585E48(nSize);
    }
    return (void*)g_00000001416EC0E8;
}

// Copies the string, terminator included, into a new block from the engine allocator.
// 0x0000000141435600
char* sub_0000000141435600(const char* pText)
{
    unsigned long long nSize = strlen(pText) + 1;
    void* pCopy = Alloc_141435600(nSize);
    if (!pCopy)
        return nullptr;
    memcpy(pCopy, pText, nSize);
    return (char*)pCopy;
}
