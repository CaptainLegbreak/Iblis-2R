struct StatList;
struct StatRecord;

struct Unit_1401CF010
{
    int type;                                       // 0x00
    unsigned int classId;                           // 0x04
    int dwUnitId;                                   // 0x08
    int mode;                                       // 0x0C
    char unk0x10[0x1BD - 0x10];
    unsigned char tableIndex;                       // 0x1BD
};

struct StateRecord_1401CF010
{
    char unk0x00[0x15];
    unsigned char nFlags15;                         // 0x15
    char unk0x16[4];
    short nCallback;                                // 0x1A
    char unk0x1C[0x30 - 0x1C];
    short nSkill;                                   // 0x30
    short nHandler;                                 // 0x32
};

struct Counter_1401CF010
{
    char unk0x00[0x68];
    int nLastId;                                    // 0x68
};

typedef void (*StateCallback_1401CF010)(Unit_1401CF010* pUnit, int nState);
typedef void (*StateHandler_1401CF010)(int nSkill, Unit_1401CF010* pUnit, void* p3, void* p4, int nValue1, int nValue2, int nId);
extern StateHandler_1401CF010 g_0000000141628C60[2];    // 0x0000000141628C60
extern StateCallback_1401CF010 g_0000000141628C70[31];  // 0x0000000141628C70
extern Counter_1401CF010* g_0000000141E11688;   // 0x0000000141E11688

StateRecord_1401CF010* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
StatList* sub_0000000140254A60(Unit_1401CF010* pUnit, int nId);   // 0x0000000140254A60
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
int STATLIST_SetStatValue(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x0000000140254220
void sub_00000001401453B0(Unit_1401CF010* pUnit, void* pUnused, int nId);   // 0x00000001401453B0
void sub_0000000140144C60(Unit_1401CF010* pUnit, int nSkill, int nValue1, int nValue2, int nId, StateHandler_1401CF010 pfnHandler, int bFlag, int nState);   // 0x0000000140144C60
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline int GetStat(unsigned char nVersion, StatList* pStatList, int nStat)
{
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0(pStatList, nStat << 16, pRecord);
}

// Runs a state's start: its callback, and when the state gives a skill, the state's stat list gets an id and the
// skill's handler runs with the list's two values.
// 0x00000001401CF010
void sub_00000001401CF010(Unit_1401CF010* pUnit, int nState)
{
    if (!pUnit)
        return;
    const unsigned char nVersion = pUnit->tableIndex;
    StateRecord_1401CF010* pRecord = sub_00000001401B75D0(nVersion, nState);
    if (!pRecord)
        return;
    if (pRecord->nFlags15 & 1)
    {
        if (pUnit->type == 1 ? pUnit->mode == 0x0C : pUnit->type == 0 && pUnit->mode == 0x11)
            return;
    }
    if ((unsigned short)pRecord->nCallback <= 0x1E && g_0000000141628C70[pRecord->nCallback])
        g_0000000141628C70[pRecord->nCallback](pUnit, nState);
    if (pRecord->nSkill < 0)
        return;
    StatList* pStatList = sub_0000000140254A60(pUnit, nState);
    if (!pStatList)
        return;
    const int nValue1 = GetStat(nVersion, pStatList, 0x15E);
    const int nValue2 = GetStat(nVersion, pStatList, 0x15F);
    int nId = GetStat(nVersion, pStatList, 0xCA);
    if (!nId)
    {
        if (!g_0000000141E11688)
            nId = -1;
        else
        {
            const int nLast = g_0000000141E11688->nLastId;
            nId = nLast == 0x7FFFFFFE ? 1 : nLast + 1;
            g_0000000141E11688->nLastId = nId;
        }
        STATLIST_SetStatValue(nVersion, pStatList, 0xCA, nId, 0);
    }
    const short nSkill = pRecord->nSkill;
    const short nHandler = pRecord->nHandler;
    if (nSkill >= 0 && nHandler > 0)
        sub_00000001401453B0(pUnit, nullptr, nState);
    if (nSkill >= 0 && nHandler > 0)
    {
        const int nSkillId = nSkill;
        if ((unsigned short)nHandler <= 1)
        {
            if (StateHandler_1401CF010 pfnHandler = g_0000000141628C60[nHandler])
            {
                if (nSkillId == 0xE)
                    pfnHandler(nSkillId, pUnit, nullptr, nullptr, nValue1, nValue2, nId);
                else
                    sub_0000000140144C60(pUnit, nSkillId, nValue1, nValue2, nId, pfnHandler, 1, nState);
            }
        }
    }
}
