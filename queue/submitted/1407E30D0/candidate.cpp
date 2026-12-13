extern int g_0000000141D38140;   // 0x0000000141D38140

struct sub_00000001407E30D0_Entry
{
    float fScale;
    int nA;
    int nB;
    int nC;
    int nD;
    int nE;
};

struct sub_00000001407E30D0_Array
{
    sub_00000001407E30D0_Entry* pEntries;
    unsigned int nCount;
};

// Resets every entry.
// 0x00000001407E30D0
void sub_00000001407E30D0(void* pUnused1, void* pUnused2, void* pUnused3, sub_00000001407E30D0_Array* pArray)
{
    for (unsigned int i = 0; i < pArray->nCount; i++)
    {
        pArray->pEntries[i].fScale = 1.0f;
        pArray->pEntries[i].nA = 0;
        pArray->pEntries[i].nB = pArray->pEntries[i].nA;
        pArray->pEntries[i].nC = g_0000000141D38140;
        pArray->pEntries[i].nD = 1;
        pArray->pEntries[i].nE = 0;
    }
}
