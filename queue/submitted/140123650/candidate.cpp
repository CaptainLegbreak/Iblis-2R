// Full primary ClientMissile7525 +actual modern7-slot opaque Overlay API (same supported complete0E2380 body proof). uint32 class-value view preserves bits.
// Looks up the unit's record (dataset version and classId, or version0/classallones with no unit) and, when its count at 0x58 is
// positive, applies it to the target (0x1400E2380). Always returns 1.

struct Record_1400DD730
{
    char _00[0x58];
    short n58;
};
Record_1400DD730* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730
// Actual dataset version byte1BD; same canonical Missile row overlay58 projection.

void sub_00000001400E2380(void* pTarget, int nCount, int nMode, int nArg3, int nArg4, int nArg5, int nArg6);   // 0x00000001400E2380

struct Unit_0000000140123650
{
    int nUnk00;
    unsigned nId;                    // 0x04
    char pad08[0x1B5];
    unsigned char nType;        // 0x1BD
};

// 0x0000000140123650
int sub_0000000140123650(Unit_0000000140123650* pUnit, void* pTarget)
{
    if (pTarget)
    {
        unsigned char nType;
        unsigned nId;
        if (!pUnit)
        {
            nType = 0;
            nId = ~0u;
        }
        else
        {
            nType = pUnit->nType;
            nId = pUnit->nId;
        }
        Record_1400DD730* pEntry = sub_00000001400DD730(nType, static_cast<int>(nId));
        if (pEntry && pEntry->n58 > 0)
            sub_00000001400E2380(pTarget, pEntry->n58, 2, 0, 0, 0, 0);
    }
    return 1;
}
