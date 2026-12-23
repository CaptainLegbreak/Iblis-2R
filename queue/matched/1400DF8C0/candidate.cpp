struct Entry_1400DF040;

struct Unit
{
    unsigned int type;                // 0x00
    unsigned int classId;                 // 0x04
    char pad08[0xC - 0x8];
    int nC;                                 // 0x0C
    char pad10[0x40 - 0x10];
    void* p40;                              // 0x40
    char pad48[0x58 - 0x48];
    int n58;                                // 0x58
    char pad5C[0x78 - 0x5C];
    unsigned char* p78;                     // 0x78
};

struct Coords_1400DF8C0
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

void sub_0000000140293F90(Unit*, unsigned*, unsigned*, int*);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001400DF620(Unit* pUnit, int nKey);   // 0x00000001400DF620
void* sub_00000001400DF2A0(Unit* pUnit, int nKey);   // 0x00000001400DF2A0
void sub_00000001400DF760(Unit* pUnit, int nKey);   // 0x00000001400DF760
struct Object_1400DD640;
Entry_1400DF040* sub_00000001400DF040(Object_1400DD640* pUnit, int nId, unsigned int nKey);   // 0x00000001400DF040

// The unit's entry for an id under a key (-1: the unit's own): prepares it by unit type first (players, monsters,
// objects), null for other types.
// 0x00000001400DF8C0
Entry_1400DF040* sub_00000001400DF8C0(Unit* pUnit, int nId, int nKey)
{
    unsigned int nUnitType;
    {
        unsigned int nType;
        unsigned int nClassId;
        int nValue;
        int nCurrent;
        if (!pUnit)
        {
            nType = 6;
            nCurrent = 0;
            nClassId = (unsigned int)-1;
        }
        else
        {
            nType = pUnit->type;
            nClassId = pUnit->classId;
            if (nType <= 1 && pUnit->p40)
                nCurrent = pUnit->n58;
            else
            {
                // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth
                // argument that 0x140293F90 never reads and that link-time code generation dropped.
                Coords_1400DF8C0 tCoords = *reinterpret_cast<Coords_1400DF8C0*>(&pUnit->classId);
                nCurrent = tCoords.Get(2);
            }
        }
        nValue = nCurrent;
        sub_0000000140293F90(pUnit, &nType, &nClassId, &nValue);
        if (nKey == -1)
            nKey = nValue;
        nUnitType = nType;
    }
    if (nUnitType == 1)
    {
        sub_00000001400DF620(pUnit, nKey);
        return sub_00000001400DF040((Object_1400DD640*)pUnit, nId, nKey);
    }
    if (nUnitType == 0)
    {
        if (sub_00000001400DF2A0(pUnit, nKey) && pUnit && pUnit->p78)
            pUnit->p78[(unsigned int)nKey * 2ull] = 1;
        return sub_00000001400DF040((Object_1400DD640*)pUnit, nId, (unsigned int)-1);
    }
    if (nUnitType == 2)
    {
        sub_00000001400DF760(pUnit, nKey);
        return sub_00000001400DF040((Object_1400DD640*)pUnit, nId, (unsigned int)-1);
    }
    return nullptr;
}
