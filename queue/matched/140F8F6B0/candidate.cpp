struct Desc_140F8F6B0
{
    unsigned char aUnknown00[0xC];
    int nMode;
};
void* sub_0000000140F925F0(void* pA, void* pB, void* pC, void* pD, Desc_140F8F6B0* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F925F0
void* sub_0000000140F91F30(void* pA, void* pB, void* pC, void* pD, Desc_140F8F6B0* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F91F30

// 0x0000000140F8F6B0
void* sub_0000000140F8F6B0(void* pA, void* pB, void* pC, void* pD, Desc_140F8F6B0* pDesc, void* pE, int nF, void* pG)
{
    if (pDesc->nMode == 0)
        return sub_0000000140F925F0(pA, pB, pC, pD, pDesc, pE, nF, pG);
    return sub_0000000140F91F30(pA, pB, pC, pD, pDesc, pE, nF, pG);
}
