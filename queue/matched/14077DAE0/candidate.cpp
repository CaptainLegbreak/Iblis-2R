typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 16, 0);
    return sub_0000000140771CE0(pMemory, nSize, 16, 0);
}

struct Array_14077DAE0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// Resizes the array's storage to nCount entries of 16 bytes.
// 0x000000014077DAE0
bool sub_000000014077DAE0(Array_14077DAE0* pArray, unsigned int nCount)
{
    void* pData = Reallocate(pArray->pData, (unsigned long long)nCount * 16);
    if (!pData)
        return false;
    pArray->pData = pData;
    pArray->nCapacity = nCount;
    return true;
}
