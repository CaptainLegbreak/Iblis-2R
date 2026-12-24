struct Unit_140185C60
{
    int nType;                          // 0x000
    char aUnk004[0x8];                  // 0x004
    int nClassId;                       // 0x00C
    char aUnk010[0x114];                // 0x010
    unsigned int dwFlags;               // 0x124
    unsigned int dwFlagsEx;             // 0x128
};

int sub_0000000140255B30(Unit_140185C60* pUnit, int nValue);   // 0x0000000140255B30
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0

inline bool NeedsCheck_140185C60(Unit_140185C60* pUnit)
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

// For flagged units (and some player/monster class ids) tries 0x140255B30 first; otherwise, or when that
// returns 0, calls 0x1402554A0 with a zero third argument.
// 0x0000000140185C60
void sub_0000000140185C60(void* pContext, Unit_140185C60* pUnit, int nValue)
{
    if (NeedsCheck_140185C60(pUnit) && sub_0000000140255B30(pUnit, nValue))
        return;
    sub_00000001402554A0((D2UnitStrc*)pUnit, nValue, 0);
}
