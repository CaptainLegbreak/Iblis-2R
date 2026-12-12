struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    unsigned int dwClassId;                 // +0x04
    char _unk0x08[0x124 - 0x08];
    unsigned int dwFlagEx;                  // +0x124
};

// 0x0000000140184D00
void sub_0000000140184D00(D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    if (0x20F == (short)nClassId && pUnit)
        pUnit->dwFlagEx &= ~2u;
}
