// Frees the two owned buffers at +0x48 and +0x38 through the free hook (or the fallback free) and clears them.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

inline void FreeMemory_141064760(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Owner_141064760
{
    char aUnk00[0x38];
    void* pFirst;                               // 0x38
    char aUnk40[0x8];
    void* pSecond;                              // 0x48
};

// 0x0000000141064760
Owner_141064760* sub_0000000141064760(Owner_141064760* pOwner)
{
    if (pOwner->pSecond)
    {
        FreeMemory_141064760(pOwner->pSecond);
        pOwner->pSecond = nullptr;
    }
    if (pOwner->pFirst)
    {
        FreeMemory_141064760(pOwner->pFirst);
        pOwner->pFirst = nullptr;
    }
    return pOwner;
}
