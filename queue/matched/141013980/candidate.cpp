struct Desc_141013980
{
    unsigned char aUnknown00[0xC];
    int nMode;
};
void* sub_00000001410168C0(void* pA, void* pB, void* pC, void* pD, Desc_141013980* pDesc, void* pE, int nF, void* pG);   // 0x00000001410168C0
void* sub_0000000141016200(void* pA, void* pB, void* pC, void* pD, Desc_141013980* pDesc, void* pE, int nF, void* pG);   // 0x0000000141016200

// 0x0000000141013980
void* sub_0000000141013980(void* pA, void* pB, void* pC, void* pD, Desc_141013980* pDesc, void* pE, int nF, void* pG)
{
    if (pDesc->nMode == 0)
        return sub_00000001410168C0(pA, pB, pC, pD, pDesc, pE, nF, pG);
    return sub_0000000141016200(pA, pB, pC, pD, pDesc, pE, nF, pG);
}
