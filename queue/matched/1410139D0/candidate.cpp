struct Desc_1410139D0
{
    unsigned char aUnknown00[0xC];
    int nMode;
};
void* sub_0000000141016C20(void* pA, void* pB, void* pC, void* pD, Desc_1410139D0* pDesc, void* pE, int nF, void* pG);   // 0x0000000141016C20
void* sub_00000001410164E0(void* pA, void* pB, void* pC, void* pD, Desc_1410139D0* pDesc, void* pE, int nF, void* pG);   // 0x00000001410164E0

// 0x00000001410139D0
void* sub_00000001410139D0(void* pA, void* pB, void* pC, void* pD, Desc_1410139D0* pDesc, void* pE, int nF, void* pG)
{
    if (pDesc->nMode == 0)
        return sub_0000000141016C20(pA, pB, pC, pD, pDesc, pE, nF, pG);
    return sub_00000001410164E0(pA, pB, pC, pD, pDesc, pE, nF, pG);
}
