struct StatList;
struct StatRecord;

struct Unit_14018CB40
{
    int type;                                       // 0x00
    unsigned int classId;                           // 0x04
    int dwUnitId;                                   // 0x08
    int mode;                                       // 0x0C
    char unk0x10[0x1BD - 0x10];
    unsigned char tableIndex;                       // 0x1BD
};

struct StateRecord_14018CB40
{
    char unk0x00[0x15];
    unsigned char nFlags15;                         // 0x15
    char unk0x16[4];
    short nCallback;                                // 0x1A
    char unk0x1C[0x30 - 0x1C];
    short nSkill;                                   // 0x30
    short nHandler;                                 // 0x32
};

struct Counter_14018CB40
{
    char unk0x00[0x68];
    int nLastId;                                    // 0x68
};

typedef void (*StateCallback_14018CB40)(Unit_14018CB40* pUnit, int nState);
typedef void (*StateHandler_14018CB40)(int nSkill, Unit_14018CB40* pUnit, void* p3, void* p4, int nValue1, int nValue2, int nId);
extern StateHandler_14018CB40 g_0000000141628C60[2];    // 0x0000000141628C60
extern StateCallback_14018CB40 g_000000014156CE30[31];  // 0x000000014156CE30
extern Counter_14018CB40* g_0000000141D22448;   // 0x0000000141D22448

StateRecord_14018CB40* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
StatList* sub_000000014020EC20(Unit_14018CB40* pUnit, int nId);   // 0x000000014020EC20
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
int STATLIST_SetStatValue(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x000000014020E3E0
void sub_000000014011F860(Unit_14018CB40* pUnit, void* pUnused, int nId);   // 0x000000014011F860
void sub_000000014075F1C0(Unit_14018CB40* pUnit, int nSkill, int nValue1, int nValue2, int nId, StateHandler_14018CB40 pfnHandler, int bFlag, int nState);   // 0x000000014075F1C0
// iblis: differs this unit's own view of the types; same registers and sizes

__forceinline int GetStat(unsigned char nVersion, StatList* pStatList, int nStat)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pStatList, nStat << 16, pRecord);
}

// Runs a state's start: its callback, and when the state gives a skill, the state's stat list gets an id and the
// skill's handler runs with the list's two values.
// 0x000000014018CB40
void sub_000000014018CB40(Unit_14018CB40* pUnit, int nState)
{
    if (!pUnit)
        return;
    const unsigned char nVersion = pUnit->tableIndex;
    StateRecord_14018CB40* pRecord = sub_0000000140180910(nVersion, nState);
    if (!pRecord)
        return;
    if (pRecord->nFlags15 & 1)
    {
        if (pUnit->type == 1 ? pUnit->mode == 0x0C : pUnit->type == 0 && pUnit->mode == 0x11)
            return;
    }
    if ((unsigned short)pRecord->nCallback <= 0x1E && g_000000014156CE30[pRecord->nCallback])
        g_000000014156CE30[pRecord->nCallback](pUnit, nState);
    if (pRecord->nSkill < 0)
        return;
    StatList* pStatList = sub_000000014020EC20(pUnit, nState);
    if (!pStatList)
        return;
    const int nValue1 = GetStat(nVersion, pStatList, 0x15E);
    const int nValue2 = GetStat(nVersion, pStatList, 0x15F);
    int nId = GetStat(nVersion, pStatList, 0xCA);
    if (!nId)
    {
        if (!g_0000000141D22448)
            nId = -1;
        else
        {
            const int nLast = g_0000000141D22448->nLastId;
            nId = nLast == 0x7FFFFFFE ? 1 : nLast + 1;
            g_0000000141D22448->nLastId = nId;
        }
        STATLIST_SetStatValue(nVersion, pStatList, 0xCA, nId, 0);
    }
    const short nSkill = pRecord->nSkill;
    const short nHandler = pRecord->nHandler;
    if (nSkill >= 0 && nHandler > 0)
        sub_000000014011F860(pUnit, nullptr, nState);
    if (nSkill >= 0 && nHandler > 0)
    {
        const int nSkillId = nSkill;
        if ((unsigned short)nHandler <= 1)
        {
            if (StateHandler_14018CB40 pfnHandler = g_0000000141628C60[nHandler])
            {
                if (nSkillId == 0xE)
                    pfnHandler(nSkillId, pUnit, nullptr, nullptr, nValue1, nValue2, nId);
                else
                    sub_000000014075F1C0(pUnit, nSkillId, nValue1, nValue2, nId, pfnHandler, 1, nState);
            }
        }
    }
}
