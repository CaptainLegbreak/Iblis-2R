typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Element_14093F940
{
    virtual void Destruct(int nFlags);      // slot 0
    char aData[0x60];
};

struct Array_14093F940
{
    Element_14093F940* pData;   // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element and frees the storage.
// 0x000000014093F940
void sub_000000014093F940(Array_14093F940* pArray)
{
    if (pArray->pData)
    {
        int nCount = pArray->nCount;
        Element_14093F940* pEnd = pArray->pData + (unsigned int)nCount;
        for (long long i = -nCount; i < 0; ++i)
            pEnd[i].Destruct(0);
    }
    if (pArray->pData)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pArray->pData, 0);
        else
            sub_00000001407E3030(pArray->pData, 0);
        pArray->pData = 0;
    }
}
