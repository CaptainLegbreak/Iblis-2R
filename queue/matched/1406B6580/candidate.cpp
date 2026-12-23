extern "C" float roundf(float fValue);

struct ScrollController_1406B6360
{
    char unk0x00[0x5BC];
    int nMin;                               // 0x5BC
    int nMax;                               // 0x5C0
};

void sub_00000001406B6360(ScrollController_1406B6360* pThis, int nValue, bool bManual, bool bNotify);   // 0x00000001406B6360

// 0x00000001406B6580
void sub_00000001406B6580(ScrollController_1406B6360* pThis, float fRatio, bool bFlag)
{
    int nValue;
    if (fRatio >= 1.0f)
        nValue = pThis->nMax;
    else if (fRatio <= 0.0f)
        nValue = pThis->nMin;
    else
        nValue = (int)roundf((float)(pThis->nMax - pThis->nMin) * fRatio + (float)pThis->nMin);
    sub_00000001406B6360(pThis, nValue, bFlag, true);
}
