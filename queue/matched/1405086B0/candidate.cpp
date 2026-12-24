struct sub_00000001405086B0_Entry
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
};

struct sub_00000001405086B0_List
{
    char pad0x00[0x38];
    sub_00000001405086B0_Entry* pEntries;          // 0x38
};

// 0x00000001405086B0
void sub_00000001405086B0(sub_00000001405086B0_List* pList, unsigned long long nFirst, unsigned long long nSecond)
{
    sub_00000001405086B0_Entry* pEntries = pList->pEntries;
    sub_00000001405086B0_Entry* pSecond = &pEntries[nSecond];
    sub_00000001405086B0_Entry tTemp = pEntries[nFirst];
    pEntries[nFirst] = *pSecond;
    *pSecond = tTemp;
}
