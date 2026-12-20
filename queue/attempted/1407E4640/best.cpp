typedef void (*Free_1407E41B0)(void* pMemory, int nFlags);
extern Free_1407E41B0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct EntryArray_1407E41B0;
void sub_00000001407E41B0(EntryArray_1407E41B0* pThis);   // 0x00000001407E41B0

struct Group_1407E4640
{
    void* p00;                              // 0x00
    char aEntries[0x10];                    // 0x08, an EntryArray_1407E41B0
    void* pData;                            // 0x18
    void* p20;                              // 0x20

    ~Group_1407E4640()
    {
        if (pData)
            FreeMemory(pData);
        pData = nullptr;
        sub_00000001407E41B0(reinterpret_cast<EntryArray_1407E41B0*>(aEntries));
    }
};

struct GroupArray_1407E4640
{
    Group_1407E4640* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
};

inline void DestroyRange(Group_1407E4640* p, long long n)
{
    for (; n; --n, ++p)
        p->~Group_1407E4640();
}

// Destroys every group (its data block and its entry array) and frees the group array.
// 0x00000001407E4640
void sub_00000001407E4640(GroupArray_1407E4640* pArray)
{
    if (!pArray->pData)
        return;
    Group_1407E4640* pEnd = pArray->pData + pArray->nCount;
    int nDelta = (int)(0 - pArray->nCount);
    if (nDelta < 0)
        DestroyRange(pEnd + nDelta, -(long long)nDelta);
    if (pArray->pData)
    {
        FreeMemory(pArray->pData);
        pArray->pData = nullptr;
    }
}
