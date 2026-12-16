typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

struct Entry_140F0C5C0
{
    unsigned char a[0x18];
};

struct TripleArray_140F0C5C0
{
    Entry_140F0C5C0* pData;    // 0x00
    char aUnknown08[0x04];
    unsigned int nCount;        // 0x0C
};

inline void* Reallocate_140F0C5C0(void* pData, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
        }
        return 0;
    }
    return g_0000000141DE7260 ? g_0000000141DE7260(pData, nSize, 0x40, 0) : sub_00000001407E2E00(pData, nSize, 0x40, 0);
}

// Resizes the array to nCount 0x18-byte entries. A zero count frees the storage and reports failure, as does a failed
// reallocation; on success the new storage and count are stored.
// 0x0000000140F0C5C0
bool sub_0000000140F0C5C0(TripleArray_140F0C5C0* pArray, unsigned int nCount)
{
    void* pNew = Reallocate_140F0C5C0(pArray->pData, (unsigned long long)nCount * 0x18);
    if (!pNew)
        return false;
    pArray->pData = (Entry_140F0C5C0*)pNew;
    pArray->nCount = nCount;
    return true;
}
