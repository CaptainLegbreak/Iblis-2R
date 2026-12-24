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
struct StringView_1401A9400
{
    const char* data;
    unsigned long long size;
};

int sub_000000014022BB30(Unit* unit);   // 0x000000014022BB30
int sub_000000014020FB70(Unit*);   // 0x000000014020FB70
int sub_0000000140228C10(Unit*);   // 0x0000000140228C10
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*);   // 0x000000014020BB70
void* sub_0000000140477D70(const StringView_1401A9400*);   // 0x0000000140477D70
int sub_000000014014F1F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014014F1F0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, pRecord);
}

inline const char* Text(const StringView_1401A9400& tName)
{
    return (const char*)sub_0000000140477D70(&tName);
}

// 0x00000001401D0440
void sub_00000001401D0440(Unit* pUnit, char* szOutput)
{
    if (!sub_000000014022BB30(pUnit) || sub_000000014020FB70(pUnit) <= 0 || sub_0000000140228C10(pUnit))
        return;
    char szText[1024];
    StringView_1401A9400 view; const int nMaximum = sub_000000014020FB70(pUnit); const int nCurrent = GetStat(pUnit, 0x48); view = { "ItemStats1d", 11 }; const char* szFormat = (const char*)sub_0000000140477D70(&view);
    sub_000000014014F1F0(szText, szFormat, nCurrent, nMaximum);
    sub_0000000140B4BB80(szOutput, 1024, szText);
    view = { "newline", 7 };
    sub_0000000140B4BB80(szOutput, 1024, (const char*)sub_0000000140477D70(&view));
}
