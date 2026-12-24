// Frees the two owned buffers at +0x48 and +0x38 through the free hook (or the fallback free) and clears them.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

inline void FreeMemory_140FE0490(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Owner_140FE0490
{
    char aUnk00[0x38];
    void* pFirst;                               // 0x38
    char aUnk40[0x8];
    void* pSecond;                              // 0x48
};

// 0x0000000140FE0490
Owner_140FE0490* sub_0000000140FE0490(Owner_140FE0490* pOwner)
{
    if (pOwner->pSecond)
    {
        FreeMemory_140FE0490(pOwner->pSecond);
        pOwner->pSecond = nullptr;
    }
    if (pOwner->pFirst)
    {
        FreeMemory_140FE0490(pOwner->pFirst);
        pOwner->pFirst = nullptr;
    }
    return pOwner;
}
