// Appends the "durability" line of an item (current of maximum) to the description, unless it has none, is
// indestructible or is thrown.
struct StatList;
struct StatRecord;
struct Unit
{
    char pad_0000[0x88];
    StatList* stats;            // 0x88
    char pad_0090[0x12D];
    unsigned char tableIndex;   // 0x1BD
};
struct StringView_1401EB9D0
{
    const char* data;
    unsigned long long size;
};

int sub_0000000140272840(Unit* unit);   // 0x0000000140272840
int sub_0000000140256330(Unit*);   // 0x0000000140256330
int sub_000000014026FA00(Unit*);   // 0x000000014026FA00
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
void* sub_00000001404C3C50(const StringView_1401EB9D0*);   // 0x00000001404C3C50
int sub_0000000140183B50(char* szBuffer, const char* szFormat, ...);   // 0x0000000140183B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, pRecord);
}

inline const char* Text(const StringView_1401EB9D0& tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}

// 0x0000000140213590
void sub_0000000140213590(Unit* pUnit, char* szOutput)
{
    if (!sub_0000000140272840(pUnit) || sub_0000000140256330(pUnit) <= 0 || sub_000000014026FA00(pUnit))
        return;
    char szText[1024];
    StringView_1401EB9D0 view; const int nMaximum = sub_0000000140256330(pUnit); const int nCurrent = GetStat(pUnit, 0x48); view = { "ItemStats1d", 11 }; const char* szFormat = (const char*)sub_00000001404C3C50(&view);
    sub_0000000140183B50(szText, szFormat, nCurrent, nMaximum);
    sub_0000000140BC5F20(szOutput, 1024, szText);
    view = { "newline", 7 };
    sub_0000000140BC5F20(szOutput, 1024, (const char*)sub_00000001404C3C50(&view));
}
