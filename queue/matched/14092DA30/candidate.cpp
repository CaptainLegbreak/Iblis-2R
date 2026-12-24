struct Config_14092DA30
{
    char _pad00[0x88];
    bool bEnabled;                  // 0x88
};

struct Array_14092DA30
{
    char* pData;                    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870

// 0x000000014092DA30
void sub_000000014092DA30(Array_14092DA30* pArray)
{
    unsigned int nValue = g_00000001418BE870->bEnabled ? 0xFFFFFFFF : 0;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        *(unsigned int*)(pArray->pData + i * pArray->nStride) = nValue;
    }
}
