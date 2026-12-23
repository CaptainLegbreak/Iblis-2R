// argument 5 of sub_0000000140293F90 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// The unit's class id as it is drawn: for a player, the callee may substitute it (with the type and mode).
struct D2UnitStrc
{
    int dwUnitType;                 // +0x00
    unsigned int dwClassId;         // +0x04
    int id;                         // +0x08
    int mode;                       // +0x0C
    char _unk0x10[0x30];
    void* p40;                      // +0x40
    char _unk0x48[0x10];
    int n58;                        // +0x58
};

void sub_0000000140293F90(D2UnitStrc* pUnit, int* pType, int* pClassId, int* pMode, int nUnused);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140140DF0
int sub_0000000140140DF0(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        int nType = pUnit->dwUnitType;
        int nClassId = pUnit->dwClassId;
        int nMode = ((unsigned int)nType <= 1 && pUnit->p40) ? pUnit->n58 : pUnit->mode;
        if (nType == 0)
        {
            sub_0000000140293F90(pUnit, &nType, &nClassId, &nMode, 0);
            return nClassId;
        }
        return nClassId;
    }
    return -1;
}
