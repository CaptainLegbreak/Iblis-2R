struct Unit_140400670
{
    unsigned char pad000[0xE8];
    int nX;                     // 0xE8
    int nY;                     // 0xEC
    unsigned char pad0F0[0x34];
    unsigned int dwFlagsA;      // 0x124
    unsigned int dwFlagsB;      // 0x128
};

Unit_140400670* sub_00000001403772D0(void* pGame, int nX, int nY);   // 0x00000001403772D0
// iblis: differs this caller tests the returned unit and reads its flags, so the lookup returns the unit.

// Marks the target when the source stands on a cell whose occupant lacks the 0x200 flag.
// 0x0000000140400670
void sub_0000000140400670(void* pGame, Unit_140400670* pSource, Unit_140400670* pTarget)
{
    if (pSource && (pSource->dwFlagsB & 0x400))
    {
        Unit_140400670* pOccupant = sub_00000001403772D0(pGame, pSource->nX, pSource->nY);
        if (pOccupant && !(pOccupant->dwFlagsA & 0x200) && pTarget)
            pTarget->dwFlagsA |= 0x20000;
    }
}
