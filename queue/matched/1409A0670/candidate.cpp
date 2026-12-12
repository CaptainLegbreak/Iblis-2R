struct Config_1409A0670
{
    char _pad00[0x88];
    bool bEnabled;                  // 0x88
};

struct Array_1409A0670
{
    char* pData;                    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

extern Config_1409A0670* g_00000001419ADDE0;   // 0x00000001419ADDE0

// 0x00000001409A0670
void sub_00000001409A0670(Array_1409A0670* pArray)
{
    unsigned int nValue = g_00000001419ADDE0->bEnabled ? 0xFFFFFFFF : 0;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        *(unsigned int*)(pArray->pData + i * pArray->nStride) = nValue;
    }
}
