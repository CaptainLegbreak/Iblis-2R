typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_140214DE0
{
    char unk0x000[0x134];
    short w134; // 0x134
};

struct Record_14008A210
{
    char unk0x00[0x88];
    short nValue; // 0x88
};

struct Record_14008A1A0
{
    char unk0x00[0x86];
    short nValue; // 0x86
};

Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex); // 0x0000000140214DE0
Record_14008A210* sub_000000014008A210(uint8_t nVersion, int nId);         // 0x000000014008A210
Record_14008A1A0* sub_000000014008A1A0(uint8_t nVersion, int nId);         // 0x000000014008A1A0

struct Source_1400AC000
{
    int nType; // 0x00
    char unk0x04[0x30];
    int nId; // 0x34
};

struct Unit_1400AC000
{
    int nUnitType; // 0x00
    int nClassId;  // 0x04
    char unk0x08[0x08];
    Source_1400AC000* pSource; // 0x10
    char unk0x18[0x1A5];
    uint8_t nVersion; // 0x1BD
};

inline bool IsType(Source_1400AC000* p, int n)
{
    return p && p->nType == n;
}
// Returns the unit's value from its class record when positive; an item whose source is a type-7 or type-5 record
// takes that record's value instead when positive. Zero when nothing applies.
// 0x00000001400AC000
int sub_00000001400AC000(Unit_1400AC000* pUnit)
{
    int nResult = 0;
    uint8_t nVersion;
    unsigned int nClassId;
    if (!pUnit)
    {
        nVersion = 0;
        nClassId = 0xFFFFFFFFu;
    }
    else
    {
        nVersion = pUnit->nVersion;
        nClassId = pUnit->nClassId;
    }
    Record_140214DE0* pRecord = sub_0000000140214DE0(nVersion, nClassId);
    if (pRecord && pRecord->w134 > 0)
        nResult = pRecord->w134;
    if (pUnit && pUnit->nUnitType == 4)
    {
        Source_1400AC000* pSource = pUnit->pSource;
        if (IsType(pUnit->pSource, 7))
        {
            if (pSource->nId >= 0)
            {
                Record_14008A210* pSkill = sub_000000014008A210(nVersion, pSource->nId);
                if (pSkill && pSkill->nValue > 0)
                    nResult = pSkill->nValue;
            }
        }
        else if (IsType(pUnit->pSource, 5))
        {
            Record_14008A1A0* pOther = sub_000000014008A1A0(nVersion, pSource->nId);
            if (pOther && pOther->nValue > 0)
                nResult = pOther->nValue;
        }
    }
    return nResult;
}
