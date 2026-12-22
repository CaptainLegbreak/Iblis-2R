// Returns the unit's mode (+0x00), or 6 with no unit. When flag 8 (+0x128) is set the mode is first resolved
// through 0x140293F90 with the class (+0x04) and the speed: +0x58 for modes 0 and 1 with a path (+0x40), else +0x0C.
struct Unit_1400DD5D0
{
    int nMode;                              // 0x00
    int nClass;                             // 0x04
    char _unk0x08[0x04];
    int nSpeed;                             // 0x0C
    char _unk0x10[0x30];
    void* pPath;                            // 0x40
    char _unk0x48[0x10];
    int nPathSpeed;                         // 0x58
    char _unk0x5C[0xCC];
    unsigned int dwFlags;                   // 0x128
};

void sub_0000000140293F90(Unit_1400DD5D0* pUnit, int* pMode, int* pClass, int* pSpeed);   // 0x0000000140293F90

// 0x00000001400DD5D0
unsigned int sub_00000001400DD5D0(Unit_1400DD5D0* pUnit, long long u1_, long long u2_)
{
    if (pUnit)
    {
        if (!(pUnit->dwFlags & 8))
            return pUnit->nMode;
        int nMode = pUnit->nMode;
        int nSpeed;
        int nClass;
        nClass = pUnit->nClass;
        nSpeed = ((unsigned int)nMode <= 1 && pUnit->pPath) ? pUnit->nPathSpeed : pUnit->nSpeed;
        sub_0000000140293F90(pUnit, &nMode, &nClass, &nSpeed);
        return nMode;
    }
    return 6;
}
