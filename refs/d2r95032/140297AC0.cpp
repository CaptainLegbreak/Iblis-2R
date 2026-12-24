struct MonStatsRecord_1402BBF90
{
    char unk0x00[0x08];
    int anValues[0x1C];                     // 0x08
};

struct MonsterData_140297AC0
{
    char unk0x00[0x1A];
    unsigned char nTypeFlags;               // 0x1A
    char unk0x1B[0x2A - 0x1B];
    short nSuperUniqueId;                   // 0x2A
};

struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    unsigned short nClassId;                // 0x04
    char unk0x06[0x10 - 0x06];
    MonsterData_140297AC0* pMonsterData;    // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};

MonStatsRecord_1402BBF90* sub_00000001402BC010(unsigned char nVersion, int nId);   // 0x00000001402BC010
MonStatsRecord_1402BBF90* sub_00000001402BBF90(unsigned char nVersion, short nClassId);   // 0x00000001402BBF90
int sub_00000001402C20E0(unsigned char version, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int calc);   // 0x00000001402C20E0

// 0x0000000140297AC0
int sub_0000000140297AC0(unsigned char nMode, D2UnitStrc* pUnit, void* pArg, int nIndex)
{
    if (!pUnit || pUnit->nUnitType != 1)
        return 0;

    MonStatsRecord_1402BBF90* pRecord;
    MonsterData_140297AC0* pData = pUnit->pMonsterData;
    if (pData && (pData->nTypeFlags & 2))
        pRecord = sub_00000001402BC010(pUnit->nVersion, pData->nSuperUniqueId);
    else
        pRecord = sub_00000001402BBF90(pUnit->nVersion, pUnit->nClassId);

    if (!pRecord)
        return 0;

    return sub_00000001402C20E0(nMode, pUnit, (D2UnitStrc*)pArg, pRecord->anValues[nIndex]);
}
