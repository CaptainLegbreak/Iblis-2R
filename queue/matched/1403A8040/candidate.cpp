struct Unit_1403A8040
{
    unsigned char pad000[0xE8];
    int nX;                     // 0xE8
    int nY;                     // 0xEC
    unsigned char pad0F0[0x34];
    unsigned int dwFlagsA;      // 0x124
    unsigned int dwFlagsB;      // 0x128
};

Unit_1403A8040* sub_000000014032BC80(void* pGame, int nX, int nY);   // 0x000000014032BC80
// iblis: differs this caller tests the returned unit and reads its flags, so the lookup returns the unit.

// Marks the target when the source stands on a cell whose occupant lacks the 0x200 flag.
// 0x00000001403A8040
void sub_00000001403A8040(void* pGame, Unit_1403A8040* pSource, Unit_1403A8040* pTarget)
{
    if (pSource && (pSource->dwFlagsB & 0x400))
    {
        Unit_1403A8040* pOccupant = sub_000000014032BC80(pGame, pSource->nX, pSource->nY);
        if (pOccupant && !(pOccupant->dwFlagsA & 0x200) && pTarget)
            pTarget->dwFlagsA |= 0x20000;
    }
}
