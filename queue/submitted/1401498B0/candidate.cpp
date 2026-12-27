struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char pad08[0x1BD - 0x8];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1400670E0
{
    char pad00[0x3D];
    unsigned char nFlags3D;               // 0x3D
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
void sub_00000001400CB260(Unit* pUnit, int nValue, int nId);   // 0x00000001400CB260

inline unsigned int UNITS_GetClassId(Unit* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}
inline unsigned char UNITS_GetVersion(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

inline int HasFlag(unsigned char nVersion, int nId)
{
    Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, nId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3D & 1;
}
// Takes overlay 0x48 off a monster whose record has the flag set.
// 0x00000001401498B0
void sub_00000001401498B0(Unit* pUnit)
{
    if (HasFlag(UNITS_GetVersion(pUnit), UNITS_GetClassId(pUnit)))
        sub_00000001400CB260(pUnit, 0, 0x48);
}
