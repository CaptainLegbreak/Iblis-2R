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

extern HWND__* g_0000000141EF6E20;   // 0x0000000141EF6E20
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_0000000141D67959;   // 0x0000000141D67959
extern int g_00000001419D40E4;   // 0x00000001419D40E4
extern int g_0000000141EC1664;   // 0x0000000141EC1664

Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList*, int, StatRecord*);   // 0x0000000140250EA0

// The value of stat 0xC (layer 0) on the unit, or 0 when it has none.
inline int STATLIST_UnitGetStatValue(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return sub_0000000140250EA0(pUnit->stats, nStat << 16, pRecord);
}

// Keeps stat 0xC of the tracked unit in a byte, then posts SC_CLOSE to the main window.
// 0x000000014006C5A0
void sub_000000014006C5A0()
{
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    g_0000000141D67959 = (char)STATLIST_UnitGetStatValue(pUnit, 0xC);
    g_00000001419D40E4 = 0;
    PostMessageW(g_0000000141EF6E20, 0x112, 0xF060, 0);
    g_0000000141EC1664 = 1;
}
