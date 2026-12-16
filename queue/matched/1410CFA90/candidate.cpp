typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1410CFA90(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_1410CFA90
{
    unsigned long long nTagged;                      // +0x00 pointer | low 4 tag bits
    char tList[0x28];                                // +0x08
    int nCount;                                      // +0x30
    int nUsed;                                       // +0x34
    char _unk0x38[0x08];
    void* pExtra;                                    // +0x40
    unsigned long long nExtraSize;                   // +0x48
};

struct SmallArray_00000001407F08C0;
void sub_00000001407F08C0(SmallArray_00000001407F08C0* pArray);   // 0x00000001407F08C0

// Frees the extra block and the tagged storage (keeping the tag bits), resets the counts and clears the list.
// 0x00000001410CFA90
void sub_00000001410CFA90(Buffer_1410CFA90* pBuffer)
{
    if (pBuffer->pExtra)
    {
        Free_1410CFA90(pBuffer->pExtra);
        pBuffer->pExtra = 0;
    }
    pBuffer->nExtraSize = 0;
    if (pBuffer->nCount)
    {
        unsigned long long nTag = pBuffer->nTagged & 0xF;
        void* pStorage = reinterpret_cast<void*>(pBuffer->nTagged - nTag);
        if (pStorage)
        {
            Free_1410CFA90(pStorage);
            pBuffer->nTagged = nTag;
        }
        pBuffer->nCount = 0;
    }
    pBuffer->nUsed = 0;
    sub_00000001407F08C0(reinterpret_cast<SmallArray_00000001407F08C0*>(pBuffer->tList));
}
