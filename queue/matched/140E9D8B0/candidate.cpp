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

void* sub_0000000140E9E730(void* pOut, Desc_F21BE0* pDesc);   // 0x0000000140E9E730
void* sub_0000000140E9D8F0(void* pOut, Desc_F21BE0* pDesc);   // 0x0000000140E9D8F0

// 0x0000000140E9D8B0
void* sub_0000000140E9D8B0(void* pUnused, void* pOut, Desc_F21BE0* pDesc)
{
    if (pDesc->nFirst >= 0x10 && (!pDesc->pData || !pDesc->nCount || pDesc->nSecond >= 0x10))
        return sub_0000000140E9E730(pOut, pDesc);
    return sub_0000000140E9D8F0(pOut, pDesc);
}
