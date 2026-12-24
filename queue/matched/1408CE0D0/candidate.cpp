typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Element_1408CE0D0
{
    virtual void Destruct(int nFlags);      // slot 0
    char aData[0x60];
};

struct Array_1408CE0D0
{
    Element_1408CE0D0* pData;   // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element and frees the storage.
// 0x00000001408CE0D0
void sub_00000001408CE0D0(Array_1408CE0D0* pArray)
{
    if (pArray->pData)
    {
        int nCount = pArray->nCount;
        Element_1408CE0D0* pEnd = pArray->pData + (unsigned int)nCount;
        for (long long i = -nCount; i < 0; ++i)
            pEnd[i].Destruct(0);
    }
    if (pArray->pData)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pArray->pData, 0);
        else
            sub_0000000140771F10(pArray->pData, 0);
        pArray->pData = 0;
    }
}
