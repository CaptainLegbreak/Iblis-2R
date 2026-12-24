struct MonsterRecord
{
    unsigned char reserved[0x3D];
    unsigned char bFlag : 1;    // 0x3D
};

struct Unit_1401498B0
{
    char pad0[0x4];
    int nClassId;           // 0x04
    char pad8[0x1BD - 0x8];
    unsigned char nType;    // 0x1BD
};

MonsterRecord* sub_00000001400670E0(unsigned char nType, int nClassId);   // 0x00000001400670E0
void sub_00000001400CB260(Unit_1401498B0* pUnit, int nUnused, int nMode);   // 0x00000001400CB260

// 0x00000001401498B0
void sub_00000001401498B0(Unit_1401498B0* pUnit)
{
    int nClassId;
    unsigned char nType;
    if (pUnit)
    {
        nClassId = pUnit->nClassId;
        nType = pUnit->nType;
    }
    else
    {
        nClassId = -1;
        nType = 0;
    }
    MonsterRecord* pRecord = sub_00000001400670E0(nType, nClassId);
    if (pRecord && pRecord->bFlag)
        sub_00000001400CB260(pUnit, 0, 0x48);
}
