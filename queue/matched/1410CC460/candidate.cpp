typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1410CC460(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_1410CC460
{
    unsigned long long nTaggedData;     // 0x00; storage pointer with a 4-bit tag in the low bits
    unsigned int nFlags;                // 0x08
    char pad0C[0x30 - 0x0C];
    unsigned int nCapacity;             // 0x30
    unsigned int nSize;                 // 0x34
};

bool sub_00000001410CC500(Buffer_1410CC460* pBuffer, unsigned int nCapacity);   // 0x00000001410CC500

// Sets the size, growing the storage when it changes, or frees it when the size is zero or the buffer has no flags.
// 0x00000001410CC460
bool sub_00000001410CC460(Buffer_1410CC460* pBuffer, unsigned int nSize)
{
    if (nSize != pBuffer->nCapacity)
    {
        if (nSize == 0 || (pBuffer->nFlags & 0x7FFFFFFF) == 0)
        {
            unsigned long long nTag = pBuffer->nTaggedData & 0xF;
            void* pMemory = (void*)(pBuffer->nTaggedData - nTag);
            if (pMemory)
            {
                Free_1410CC460(pMemory);
                pBuffer->nTaggedData = nTag;
            }
            pBuffer->nCapacity = 0;
            pBuffer->nSize = 0;
            return true;
        }
        if (!sub_00000001410CC500(pBuffer, nSize))
            return false;
    }
    pBuffer->nSize = nSize;
    return true;
}
