struct Colors_1401791B0
{
    int n00, n04, n08, n0C, n10;
};
struct Entry_1400EEAE0
{
    char unk0x00[0x34];
    int n34;                                // 0x34
    char unk0x38[0x3C - 0x38];
    Colors_1401791B0 t3C;                   // 0x3C
    char unk0x50[0x58 - 0x50];
    Colors_1401791B0 t58;                   // 0x58
    char unk0x6C[0xBC - 0x6C];
    bool bBC;                               // 0xBC
};
struct DataTables_14009AA00
{
    char unk0x00[0x500];
    Entry_1400EEAE0* pEntries;              // 0x500
    int nEntries;                           // 0x508
};
extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern Entry_1400EEAE0 g_0000000141DEBE90;   // 0x0000000141DEBE90
extern int g_0000000141D25918;   // 0x0000000141D25918
extern bool g_0000000141D2591C;   // 0x0000000141D2591C
extern int g_0000000141D25920;   // 0x0000000141D25920
extern bool g_0000000141D25924;   // 0x0000000141D25924
int sub_000000014009AD10();   // 0x000000014009AD10

inline Entry_1400EEAE0* GetEntry(int nIndex)
{
    if (g_0000000141D2591C)
        return &g_0000000141DEBE90;
    if (nIndex < 0 || nIndex >= g_0000000141D259F0->nEntries)
        return nullptr;
    return &g_0000000141D259F0->pEntries[nIndex];
}
inline bool StopPreview()
{
    if (!g_0000000141D2591C || !g_0000000141D25924)
        return false;
    g_0000000141D2591C = false;
    g_0000000141D25924 = false;
    return true;
}
inline void Copy(const Colors_1401791B0* pFrom, Colors_1401791B0* pTo)
{
    pTo->n00 = pFrom->n00;
    pTo->n04 = pFrom->n04;
    pTo->n08 = pFrom->n08;
    pTo->n0C = pFrom->n0C;
    pTo->n10 = pFrom->n10;
}

// Shows the current level with the looks of another one; false when either is of the wrong kind.
// 0x00000001401791B0
bool sub_00000001401791B0(int nLevel)
{
    if (g_0000000141D2591C || g_0000000141D25924)
        StopPreview();
    Entry_1400EEAE0* const pEntry = GetEntry(nLevel);
    if (!pEntry || !pEntry->bBC)
        return false;
    const int nCurrent = sub_000000014009AD10();
    Entry_1400EEAE0* const pCurrent = GetEntry(nCurrent);
    if (!pCurrent || pCurrent->bBC)
        return false;
    g_0000000141D25918 = nLevel;
    g_0000000141D2591C = true;
    g_0000000141D25920 = nCurrent;
    g_0000000141D25924 = true;
    g_0000000141DEBE90 = *pCurrent;
    Copy(&pEntry->t3C, &g_0000000141DEBE90.t3C);
    Copy(&pEntry->t58, &g_0000000141DEBE90.t58);
    g_0000000141DEBE90.n34 = pEntry->n34;
    return true;
}
