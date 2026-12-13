extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);

typedef void (*Free_0000000141054FA0)(void* pMemory, int nFlags);
extern Free_0000000141054FA0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

#pragma pack(push, 4)
struct Table_141054FA0
{
    void* pData;                    // 0x00
    int nCount;                     // 0x08
    void* pFirst;                   // 0x0C
    int aValues[16];                // 0x14
};
#pragma pack(pop)

// 0x0000000141054FA0
void sub_0000000141054FA0(Table_141054FA0* pTable)
{
    unsigned long long nZero = 0;
    pTable->nCount = (int)nZero;
    if (pTable->pData)
    {
        if (g_0000000141DE7278)
        {
            g_0000000141DE7278(pTable->pData, 0);
        }
        else
        {
            sub_00000001407E3030(pTable->pData, 0);
        }
    }
    pTable->pData = (void*)nZero;
    pTable->pFirst = (void*)nZero;
    memset(pTable->aValues, 0, sizeof(pTable->aValues));
}
