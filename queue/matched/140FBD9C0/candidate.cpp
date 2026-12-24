typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

struct Item_140FBD8A0;
extern Item_140FBD8A0** g_0000000141DCC900;   // 0x0000000141DCC900
extern unsigned int g_0000000141DCC90C;   // 0x0000000141DCC90C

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
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

// Resizes the global table of pointers to nCount entries.
// 0x0000000140FBD9C0
bool sub_0000000140FBD9C0(void* pUnused, unsigned int nCount)
{
    void* pTable = Reallocate((void*)g_0000000141DCC900, (unsigned long long)nCount * 8);
    if (!pTable)
        return false;
    g_0000000141DCC900 = (Item_140FBD8A0**)pTable;
    g_0000000141DCC90C = nCount;
    return true;
}
