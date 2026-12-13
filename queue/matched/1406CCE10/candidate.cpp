struct Range_140682C20
{
    void* pBegin;
    void* pEnd;
    Range_140682C20(const Range_140682C20& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};

void* sub_00000001404C50D0(Range_140682C20 tRange);   // 0x00000001404C50D0
void sub_00000001406CD0D0(void* pOut, void* pValue, unsigned char nFlag);   // 0x00000001406CD0D0

struct Owner_1406CCE10
{
    char pad000[0x558];
    Range_140682C20 tRange;                 // 0x558
    char pad568[0x12C8 - 0x568];
    unsigned char nFlag;                    // 0x12C8
};

// 0x00000001406CCE10
void* sub_00000001406CCE10(Owner_1406CCE10* pOwner, void* pOut)
{
    sub_00000001406CD0D0(pOut, sub_00000001404C50D0(pOwner->tRange), pOwner->nFlag);
    return pOut;
}
