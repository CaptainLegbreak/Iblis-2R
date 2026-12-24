typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

struct Entry_140E89DC0
{
    unsigned char a[0x40];
};

struct TripleArray_140E89DC0
{
    Entry_140E89DC0* pData;    // 0x00
    char aUnknown08[0x04];
    unsigned int nCount;        // 0x0C
};

inline void* Reallocate_140E89DC0(void* pData, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
        }
        return 0;
    }
    return g_0000000141CF8050 ? g_0000000141CF8050(pData, nSize, 0x40, 0) : sub_0000000140771CE0(pData, nSize, 0x40, 0);
}

// Resizes the array to nCount 0x40-byte entries. A zero count frees the storage and reports failure, as does a failed
// reallocation; on success the new storage and count are stored.
// 0x0000000140E89DC0
bool sub_0000000140E89DC0(TripleArray_140E89DC0* pArray, unsigned int nCount)
{
    void* pNew = Reallocate_140E89DC0(pArray->pData, (unsigned long long)nCount * 0x40);
    if (!pNew)
        return false;
    pArray->pData = (Entry_140E89DC0*)pNew;
    pArray->nCount = nCount;
    return true;
}
