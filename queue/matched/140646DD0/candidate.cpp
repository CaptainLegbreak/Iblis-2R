extern "C" float roundf(float fValue);

struct ScrollController_140646BB0
{
    char unk0x00[0x5BC];
    int nMin;                               // 0x5BC
    int nMax;                               // 0x5C0
};

void sub_0000000140646BB0(ScrollController_140646BB0* pThis, int nValue, bool bManual, bool bNotify);   // 0x0000000140646BB0

// 0x0000000140646DD0
void sub_0000000140646DD0(ScrollController_140646BB0* pThis, float fRatio, bool bFlag)
{
    int nValue;
    if (fRatio >= 1.0f)
        nValue = pThis->nMax;
    else if (fRatio <= 0.0f)
        nValue = pThis->nMin;
    else
        nValue = (int)roundf((float)(pThis->nMax - pThis->nMin) * fRatio + (float)pThis->nMin);
    sub_0000000140646BB0(pThis, nValue, bFlag, true);
}
