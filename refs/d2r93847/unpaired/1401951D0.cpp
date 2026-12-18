struct D2UnitStrc;
struct D2UnitGfxDataStrc;

struct sub_00000001401951D0_ModeFlag
{
    bool bValue;                                     // +0x00
    unsigned char nPad;                              // +0x01
};

D2UnitGfxDataStrc* sub_000000014009A600(D2UnitStrc* pUnit);   // 0x000000014009A600

// 0x00000001401951D0
void sub_00000001401951D0(D2UnitStrc* pUnit, int nMode, bool bArg)
{
    D2UnitGfxDataStrc* pGfxData = sub_000000014009A600(pUnit);
    if (pGfxData)
    {
        ((sub_00000001401951D0_ModeFlag*)pGfxData)[(unsigned int)nMode].bValue = bArg;
    }
}
