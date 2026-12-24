struct D2Rect16Strc
{
    D2Rect16Strc(const D2Rect16Strc& tOther) : fA(tOther.fA), fB(tOther.fB), fC(tOther.fC), fD(tOther.fD) {}

    float fA;                               // 0x00
    float fB;                               // 0x04
    float fC;                               // 0x08
    float fD;                               // 0x0C
};

void sub_0000000140FFCD30(void* pObject, const D2Rect16Strc* pValue);   // 0x0000000140FFCD30

// Hands the callee its own copy of the value.
// 0x0000000140F8BC00
void sub_0000000140F8BC00(void* pObject, const D2Rect16Strc* pValue)
{
    D2Rect16Strc tCopy = *pValue;
    sub_0000000140FFCD30(pObject, &tCopy);
}
