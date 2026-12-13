struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    char pad10[0x30];
    void* pSequence;                        // 0x40
    char pad48[0x10];
    int nSequenceMode;                      // 0x58
};

void sub_0000000140293F90(D2UnitStrc* pUnit, unsigned int* pUnitType, unsigned int* pClassId, int* pMode);   // 0x0000000140293F90

// For a player, resolves its animation mode (the sequence's mode while one runs) through 0x140293F90; 0 otherwise.
// 0x0000000140140EC0
int sub_0000000140140EC0(D2UnitStrc* pUnit, void* pUnused, void* pUnused2)
{
    if (!pUnit)
        return 0;

    unsigned int nUnitType = pUnit->dwUnitType;
    unsigned int nClassId = pUnit->dwClassId;
    int nMode;
    if (nUnitType <= 1 && pUnit->pSequence)
        nMode = pUnit->nSequenceMode;
    else
        nMode = pUnit->mode;

    if (nUnitType != 0)
        return 0;

    sub_0000000140293F90(pUnit, &nUnitType, &nClassId, &nMode);
    return nMode;
}
