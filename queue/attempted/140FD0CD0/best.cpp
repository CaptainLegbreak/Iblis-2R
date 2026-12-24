extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);

typedef void (*Free_0000000140FD0CD0)(void* pMemory, int nFlags);
extern Free_0000000140FD0CD0 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

#pragma pack(push, 4)
struct Table_140FD0CD0
{
    void* pData;                    // 0x00
    int nCount;                     // 0x08
    void* pFirst;                   // 0x0C
    int aValues[16];                // 0x14
};
#pragma pack(pop)

// 0x0000000140FD0CD0
void sub_0000000140FD0CD0(Table_140FD0CD0* pTable)
{
    unsigned long long nZero = 0;
    pTable->nCount = (int)nZero;
    if (pTable->pData)
    {
        if (g_0000000141CF8068)
        {
            g_0000000141CF8068(pTable->pData, 0);
        }
        else
        {
            sub_0000000140771F10(pTable->pData, 0);
        }
    }
    pTable->pData = (void*)nZero;
    pTable->pFirst = (void*)nZero;
    memset(pTable->aValues, 0, sizeof(pTable->aValues));
}
