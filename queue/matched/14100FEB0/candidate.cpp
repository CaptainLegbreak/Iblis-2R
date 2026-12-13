struct D2Rect16Strc
{
    D2Rect16Strc(const D2Rect16Strc& tOther) : fA(tOther.fA), fB(tOther.fB), fC(tOther.fC), fD(tOther.fD) {}

    float fA;                               // 0x00
    float fB;                               // 0x04
    float fC;                               // 0x08
    float fD;                               // 0x0C
};

void sub_0000000141080C40(void* pObject, const D2Rect16Strc* pValue);   // 0x0000000141080C40

// Hands the callee its own copy of the value.
// 0x000000014100FEB0
void sub_000000014100FEB0(void* pObject, const D2Rect16Strc* pValue)
{
    D2Rect16Strc tCopy = *pValue;
    sub_0000000141080C40(pObject, &tCopy);
}
