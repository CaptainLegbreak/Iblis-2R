typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

struct Array_1407E47E0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// Resizes the array's storage to nCount entries of 4 bytes.
struct Buffer_1407ED9C0;

// 0x00000001407E47E0
bool sub_00000001407E47E0(Buffer_1407ED9C0* pArrayArg, unsigned int nCount)
{
    Array_1407E47E0* pArray = (Array_1407E47E0*)pArrayArg;
    void* pData = Reallocate(pArray->pData, (unsigned long long)nCount * 4);
    if (!pData)
        return false;
    pArray->pData = pData;
    pArray->nCapacity = nCount;
    return true;
}
