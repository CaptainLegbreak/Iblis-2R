typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

struct Item_141041B70;
extern Item_141041B70** g_0000000141EBBCD0;   // 0x0000000141EBBCD0
extern unsigned int g_0000000141EBBCDC;   // 0x0000000141EBBCDC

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

// Resizes the global table of pointers to nCount entries.
// 0x0000000141041C90
bool sub_0000000141041C90(void* pUnused, unsigned int nCount)
{
    void* pTable = Reallocate((void*)g_0000000141EBBCD0, (unsigned long long)nCount * 8);
    if (!pTable)
        return false;
    g_0000000141EBBCD0 = (Item_141041B70**)pTable;
    g_0000000141EBBCDC = nCount;
    return true;
}
