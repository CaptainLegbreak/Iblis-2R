struct sub_00000001401DADB0_Unit
{
    unsigned char aUnknown000[0x6A0];
    bool bActive;
    unsigned char aUnknown6A1[3];
    int nCount;
};

bool sub_000000014021BED0(sub_00000001401DADB0_Unit* pUnit, void* pContext, int nCount);   // 0x000000014021BED0

// 0x00000001401DADB0
int sub_00000001401DADB0(sub_00000001401DADB0_Unit* pUnit, void* pContext)
{
    int nGroups = 1;
    if (pUnit->bActive)
    {
        int nCount = pUnit->nCount;
        if (nCount > 4 && !sub_000000014021BED0(pUnit, pContext, nCount))
        {
            nGroups = (nCount + 3) / 4;
            if (nGroups <= 1)
            {
                nGroups = 1;
            }
        }
    }
    return nGroups - 1;
}
