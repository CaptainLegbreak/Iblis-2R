struct Unit_1401BCFE0
{
    int nType;                          // 0x000
    char aUnk004[0x8];                  // 0x004
    int nClassId;                       // 0x00C
    char aUnk010[0x114];                // 0x010
    unsigned int dwFlags;               // 0x124
    unsigned int dwFlagsEx;             // 0x128
};

int sub_000000014029D850(Unit_1401BCFE0* pUnit, int nValue);   // 0x000000014029D850
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

inline bool NeedsCheck_1401BCFE0(Unit_1401BCFE0* pUnit)
{
    if (!pUnit || (pUnit->dwFlags & 0x10000))
        return true;
    switch (pUnit->nType)
    {
    case 0:
        return pUnit->nClassId == 0 || pUnit->nClassId == 0x11;
    case 1:
        return pUnit->nClassId == 0 || pUnit->nClassId == 0xC;
    default:
        if (pUnit->dwFlagsEx & 0x4000000)
            return true;
        return false;
    }
}

// For flagged units (and some player/monster class ids) tries 0x14029D850 first; otherwise, or when that
// returns 0, calls 0x14029D1C0 with a zero third argument.
// 0x00000001401BCFE0
void sub_00000001401BCFE0(void* pContext, Unit_1401BCFE0* pUnit, int nValue)
{
    if (NeedsCheck_1401BCFE0(pUnit) && sub_000000014029D850(pUnit, nValue))
        return;
    sub_000000014029D1C0((D2UnitStrc*)pUnit, nValue, 0);
}
