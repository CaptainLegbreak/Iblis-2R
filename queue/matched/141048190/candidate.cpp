typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_141048190(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_141048190
{
    unsigned long long nTaggedData;     // 0x00; storage pointer with a 4-bit tag in the low bits
    unsigned int nFlags;                // 0x08
    char pad0C[0x30 - 0x0C];
    unsigned int nCapacity;             // 0x30
    unsigned int nSize;                 // 0x34
};

bool sub_0000000141048230(Buffer_141048190* pBuffer, unsigned int nCapacity);   // 0x0000000141048230

// Sets the size, growing the storage when it changes, or frees it when the size is zero or the buffer has no flags.
// 0x0000000141048190
bool sub_0000000141048190(Buffer_141048190* pBuffer, unsigned int nSize)
{
    if (nSize != pBuffer->nCapacity)
    {
        if (nSize == 0 || (pBuffer->nFlags & 0x7FFFFFFF) == 0)
        {
            unsigned long long nTag = pBuffer->nTaggedData & 0xF;
            void* pMemory = (void*)(pBuffer->nTaggedData - nTag);
            if (pMemory)
            {
                Free_141048190(pMemory);
                pBuffer->nTaggedData = nTag;
            }
            pBuffer->nCapacity = 0;
            pBuffer->nSize = 0;
            return true;
        }
        if (!sub_0000000141048230(pBuffer, nSize))
            return false;
    }
    pBuffer->nSize = nSize;
    return true;
}
