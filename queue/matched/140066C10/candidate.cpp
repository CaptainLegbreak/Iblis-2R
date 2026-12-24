struct HWND__;
struct StatList;
struct StatRecord;

// Only the fields this function reads.
struct Unit
{
    char pad00[0x88];
    StatList* stats;                    // 0x88
    char pad90[0x1BD - 0x90];
    unsigned char tableIndex;             // 0x1BD
};

extern "C" __declspec(dllimport) int PostMessageW(HWND__* hWnd, unsigned int nMessage, unsigned long long wParam, long long lParam);

extern HWND__* g_0000000141E07BB8;   // 0x0000000141E07BB8
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141C78748;   // 0x0000000141C78748
extern int g_00000001418E5104;   // 0x00000001418E5104
extern int g_0000000141DD238C;   // 0x0000000141DD238C

Unit* sub_000000014006B290(int);   // 0x000000014006B290
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList*, int, StatRecord*);   // 0x000000014020BB00

// The value of stat 0xC (layer 0) on the unit, or 0 when it has none.
inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_000000014020BB00(pUnit->stats, nStat << 16, pRecord);
}

// Keeps stat 0xC of the tracked unit in a byte, then posts SC_CLOSE to the main window.
// 0x0000000140066C10
void sub_0000000140066C10()
{
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    g_0000000141C78748 = (char)STATLIST_UnitGetStatValue(pUnit, 0xC);
    g_00000001418E5104 = 0;
    PostMessageW(g_0000000141E07BB8, 0x112, 0xF060, 0);
    g_0000000141DD238C = 1;
}
