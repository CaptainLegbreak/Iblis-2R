void* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
// iblis: differs the context is the unit's table version byte

struct Record_14012E9B0
{
    char unk0x00[0x4E];
    short nSkill;                           // 0x4E, negative for none
    char unk0x50[0x90 - 0x50];
    int nLevel;                             // 0x90
};

struct Unit_14012E9B0
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    unsigned char nVersion;                 // 0x1BD
};

void sub_0000000140122C10(Unit_14012E9B0* pUnit, int nSkill, int nLevel, int nMode, int nFlags);   // 0x0000000140122C10

inline int GetClassId_14012E9B0(Unit_14012E9B0* pUnit)
{
    return pUnit ? pUnit->dwClassId : -1;
}

// Looks up the unit's class record; when it names a skill (0x4E), applies it at the record's level (0x90, at least 1).
// 0x000000014012E9B0
int sub_000000014012E9B0(Unit_14012E9B0* pUnit)
{
    Record_14012E9B0* pRecord = (Record_14012E9B0*)sub_00000001400DD730(pUnit->nVersion, GetClassId_14012E9B0(pUnit));
    if (pRecord && pRecord->nSkill >= 0)
    {
        int nLevel = pRecord->nLevel;
        if (nLevel < 1)
            nLevel = 1;
        sub_0000000140122C10(pUnit, pRecord->nSkill, nLevel, 2, 0);
    }
    return 1;
}
