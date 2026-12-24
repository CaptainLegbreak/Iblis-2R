typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_14104B7C0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_14104B7C0
{
    unsigned long long nTagged;                      // +0x00 pointer | low 4 tag bits
    char tList[0x28];                                // +0x08
    int nCount;                                      // +0x30
    int nUsed;                                       // +0x34
    char _unk0x38[0x08];
    void* pExtra;                                    // +0x40
    unsigned long long nExtraSize;                   // +0x48
};

struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0

// Frees the extra block and the tagged storage (keeping the tag bits), resets the counts and clears the list.
// 0x000000014104B7C0
void sub_000000014104B7C0(Buffer_14104B7C0* pBuffer)
{
    if (pBuffer->pExtra)
    {
        Free_14104B7C0(pBuffer->pExtra);
        pBuffer->pExtra = 0;
    }
    pBuffer->nExtraSize = 0;
    if (pBuffer->nCount)
    {
        unsigned long long nTag = pBuffer->nTagged & 0xF;
        void* pStorage = reinterpret_cast<void*>(pBuffer->nTagged - nTag);
        if (pStorage)
        {
            Free_14104B7C0(pStorage);
            pBuffer->nTagged = nTag;
        }
        pBuffer->nCount = 0;
    }
    pBuffer->nUsed = 0;
    sub_000000014077F7A0(reinterpret_cast<SmallArray_000000014077F7A0*>(pBuffer->tList));
}
