// Resizes a growable buffer to the given capacity through the allocator hooks; a zero capacity frees the block and reports failure.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the free fallback is called with a flags argument in edx, like the hook it stands in for
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

struct Buffer_0000000140E88200
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};

// 0x0000000140E88200
bool sub_0000000140E88200(Buffer_0000000140E88200* pBuffer, unsigned int nCapacity)
{
    void* pData = pBuffer->pData;
    unsigned long long nBytes = nCapacity;
    if (nCapacity == 0)
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
        return false;
    }
    void* pNew;
    if (g_0000000141CF8050)
        pNew = g_0000000141CF8050(pData, nBytes, 0x40, 0);
    else
        pNew = sub_0000000140771CE0(pData, nBytes, 0x40, 0);
    if (!pNew)
        return false;
    pBuffer->pData = pNew;
    pBuffer->nCapacity = nCapacity;
    return true;
}
