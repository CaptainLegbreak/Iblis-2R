struct Desc_140F8F700
{
    unsigned char aUnknown00[0xC];
    int nMode;
};
void* sub_0000000140F92950(void* pA, void* pB, void* pC, void* pD, Desc_140F8F700* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F92950
void* sub_0000000140F92210(void* pA, void* pB, void* pC, void* pD, Desc_140F8F700* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F92210

// 0x0000000140F8F700
void* sub_0000000140F8F700(void* pA, void* pB, void* pC, void* pD, Desc_140F8F700* pDesc, void* pE, int nF, void* pG)
{
    if (pDesc->nMode == 0)
        return sub_0000000140F92950(pA, pB, pC, pD, pDesc, pE, nF, pG);
    return sub_0000000140F92210(pA, pB, pC, pD, pDesc, pE, nF, pG);
}
