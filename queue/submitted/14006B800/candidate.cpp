struct D2UnitStrc
{
    int nType;                    // 0x00
    short nClassId;               // 0x04
    char unk0x06[0x1B7];
    unsigned char nVersion;       // 0x1BD
};
int sub_000000014024D2D0(D2UnitStrc* pUnit, int bIncludeDead);   // 0x000000014024D2D0
struct Record_1400670E0
{
    char unk0x00[0x68];
    short nVelocity;                    // 0x68
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0

inline int GetClassId(const D2UnitStrc* pUnit) { return !pUnit ? -1 : pUnit->nClassId; }
inline unsigned char GetVersion(const D2UnitStrc* pUnit) { return !pUnit ? static_cast<unsigned char>(0) : pUnit->nVersion; }

inline bool HasValue(D2UnitStrc* pUnit)
{
    if (!sub_000000014024D2D0(pUnit, 0))
        return false;
    return sub_00000001400670E0(GetVersion(pUnit), GetClassId(pUnit))->nVelocity != 0;
}

// Whether the living unit's monster record has a value at 0x68.
// 0x000000014006B800
int sub_000000014006B800(void* pUnused, D2UnitStrc* pUnit)
{
    return HasValue(pUnit);
}
