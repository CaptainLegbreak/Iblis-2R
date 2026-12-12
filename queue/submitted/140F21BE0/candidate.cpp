struct Desc_F21BE0
{
    char pad0[0x10];
    unsigned int nFirst;
    char pad14[4];
    void* pData;
    int nCount;
    char pad24[4];
    unsigned int nSecond;
};

void* sub_0000000140F22A60(void* pOut, Desc_F21BE0* pDesc);   // 0x0000000140F22A60
void* sub_0000000140F21C20(void* pOut, Desc_F21BE0* pDesc);   // 0x0000000140F21C20

// 0x0000000140F21BE0
void* sub_0000000140F21BE0(void* pUnused, void* pOut, Desc_F21BE0* pDesc)
{
    if (pDesc->nFirst >= 0x10 && (!pDesc->pData || !pDesc->nCount || pDesc->nSecond >= 0x10))
        return sub_0000000140F22A60(pOut, pDesc);
    return sub_0000000140F21C20(pOut, pDesc);
}
