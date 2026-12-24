typedef void* (*sub_0000000140A74130_AllocFn)(void* pContext, unsigned long long nSize);
extern sub_0000000140A74130_AllocFn g_0000000141E791D0;   // 0x0000000141E791D0
extern void* g_0000000141E791E0;   // 0x0000000141E791E0

void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block

extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)

inline void* Alloc_1413A67D0(unsigned long long nSize)
{
    if (nSize)
    {
        if (g_0000000141E791D0)
            return g_0000000141E791D0(g_0000000141E791E0, nSize);
        return sub_00000001414F7728(nSize);
    }
    return (void*)"";
}

// Copies the string, terminator included, into a new block from the engine allocator.
// 0x00000001413A67D0
char* sub_00000001413A67D0(const char* pText)
{
    unsigned long long nSize = strlen(pText) + 1;
    void* pCopy = Alloc_1413A67D0(nSize);
    if (!pCopy)
        return nullptr;
    memcpy(pCopy, pText, nSize);
    return (char*)pCopy;
}
