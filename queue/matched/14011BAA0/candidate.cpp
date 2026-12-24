struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    char pad10[0x30];
    void* pSequence;                        // 0x40
    char pad48[0x10];
    int n58;                      // 0x58
};

struct Coords_14011BAA0
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

void sub_000000014024CFD0(D2UnitStrc* pUnit, unsigned int* pUnitType, unsigned int* pClassId, int* pMode);   // 0x000000014024CFD0
// iblis: differs this unit's own view of the types; same registers and sizes

// For a player, resolves its animation mode (the sequence's mode while one runs) through 0x14024CFD0; 0 without a unit.
// 0x000000014011BAA0
int sub_000000014011BAA0(D2UnitStrc* pUnit)
{
    if (pUnit)
    {

        unsigned int nUnitType = pUnit->dwUnitType;
        unsigned int nClassId = pUnit->dwClassId;
        int nMode;
        if (nUnitType <= 1 && pUnit->pSequence)
            nMode = pUnit->n58;
        else
        {
            // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
            // that 0x14024CFD0 never reads and that link-time code generation dropped.
            Coords_14011BAA0 tCoords = *reinterpret_cast<Coords_14011BAA0*>(&pUnit->dwClassId);
            nMode = tCoords.Get(2);
        }

        if (nUnitType != 0)
            return nMode;

        sub_000000014024CFD0(pUnit, &nUnitType, &nClassId, &nMode);
        return nMode;
    }
    return 0;
}
