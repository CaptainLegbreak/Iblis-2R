typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char unk0x000[0x134];
    short nValue;                           // 0x134
};

struct Record_14009A910
{
    char unk0x00[0x88];
    short nValue;                           // 0x88
};

struct Record_14009A8A0
{
    char unk0x00[0x86];
    short nValue;                           // 0x86
};

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
Record_14009A910* sub_000000014009A910(uint8_t nVersion, int nId);   // 0x000000014009A910
Record_14009A8A0* sub_000000014009A8A0(uint8_t nVersion, int nId);   // 0x000000014009A8A0

struct Source_1400C34C0
{
    int nType;                              // 0x00
    char unk0x04[0x30];
    int nId;                                // 0x34
};

struct Unit_1400C34C0
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    char unk0x08[0x08];
    Source_1400C34C0* pSource;              // 0x10
    char unk0x18[0x1A5];
    uint8_t nVersion;                       // 0x1BD
};

// Returns the unit's value from its class record when positive; an item whose source is a type-7 or type-5 record
// takes that record's value instead when positive. Zero when nothing applies.
// 0x00000001400C34C0
int sub_00000001400C34C0(Unit_1400C34C0* pUnit)
{
    int nResult = 0;
    uint8_t nVersion;
    int nClassId;
    if (pUnit)
    {
        nVersion = pUnit->nVersion;
        nClassId = pUnit->nClassId;
    }
    else
    {
        nVersion = 0;
        nClassId = -1;
    }
    Record_14025BCE0* pRecord = sub_000000014025BCE0(nVersion, nClassId);
    if (pRecord && pRecord->nValue > 0)
        nResult = pRecord->nValue;
    if (pUnit && pUnit->nUnitType == 4)
    {
        if (pUnit->pSource && pUnit->pSource->nType == 7)
        {
            if (pUnit->pSource->nId >= 0)
            {
                Record_14009A910* pSkill = sub_000000014009A910(nVersion, pUnit->pSource->nId);
                if (pSkill && pSkill->nValue > 0)
                    nResult = pSkill->nValue;
            }
        }
        else if (pUnit->pSource && pUnit->pSource->nType == 5)
        {
            Record_14009A8A0* pOther = sub_000000014009A8A0(nVersion, pUnit->pSource->nId);
            if (pOther && pOther->nValue > 0)
                nResult = pOther->nValue;
        }
    }
    return nResult;
}
