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

struct Coords_1400DD5D0
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

void sub_0000000140293F90(Unit_1400DD5D0* pUnit, int* pMode, int* pClass, int* pSpeed);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes

inline int Resolve(Unit_1400DD5D0* pUnit)
{
    int nMode = pUnit->nMode;
    int nClass = pUnit->nClass;
    int nSpeed;
    if ((unsigned int)nMode <= 1 && pUnit->pPath)
        nSpeed = pUnit->nPathSpeed;
    else
    {
        // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
        // that 0x140293F90 never reads and that link-time code generation dropped.
        Coords_1400DD5D0 tCoords = *reinterpret_cast<Coords_1400DD5D0*>(&pUnit->nClass);
        nSpeed = tCoords.Get(2);
    }
    sub_0000000140293F90(pUnit, &nMode, &nClass, &nSpeed);
    return nMode;
}

// 0x00000001400DD5D0
int sub_00000001400DD5D0(Unit_1400DD5D0* pUnit)
{
    if (pUnit)
    {
        if (!(pUnit->dwFlags & 8))
            return *(const volatile int*)&pUnit->nMode;
        return Resolve(pUnit);
    }
    return 6;
}
