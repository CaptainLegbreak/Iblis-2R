// Resizes a growable buffer to the given capacity through the allocator hooks; a zero capacity frees the block and reports failure.
typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the free fallback is called with a flags argument in edx, like the hook it stands in for
typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

struct Buffer_00000001407EE9B0
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};

// 0x00000001407EE9B0
bool sub_00000001407EE9B0(Buffer_00000001407EE9B0* pBuffer, unsigned int nCapacity)
{
    void* pData = pBuffer->pData;
    unsigned long long nBytes = nCapacity;
    if (nCapacity == 0)
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
        return false;
    }
    void* pNew;
    if (g_0000000141DE7260)
        pNew = g_0000000141DE7260(pData, nBytes, 0x10, 0);
    else
        pNew = sub_00000001407E2E00(pData, nBytes, 0x10, 0);
    if (!pNew)
        return false;
    pBuffer->pData = pNew;
    pBuffer->nCapacity = nCapacity;
    return true;
}
