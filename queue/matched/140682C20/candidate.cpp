struct Range_140682C20
{
    void* pBegin;
    void* pEnd;

    Range_140682C20(const Range_140682C20& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};

void* sub_00000001404C50D0(Range_140682C20 tRange);   // 0x00000001404C50D0

struct Owner_140682C20;
void sub_00000001406739B0(Owner_140682C20* pOwner);   // 0x00000001406739B0

struct Owner_140682C20
{
    char pad0[0x558];
    Range_140682C20 tRange;  // 0x558
    char pad568[0x580 - 0x568];
    void* pResult;           // 0x580
};

// 0x0000000140682C20
void sub_0000000140682C20(Owner_140682C20* pOwner)
{
    pOwner->pResult = sub_00000001404C50D0(pOwner->tRange);
    sub_00000001406739B0(pOwner);
}
