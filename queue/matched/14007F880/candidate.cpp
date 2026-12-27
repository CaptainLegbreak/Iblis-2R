struct StatList;
struct StatRecord;
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x88 - 0x10];
    StatList* stats;                    // 0x088
    char pad090[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct sub_0000000140746EF0_Client
{
    char pad00[0x80];
    void* pRelease;                         // 0x80
};
extern sub_0000000140746EF0_Client* g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
struct Context_1401203D0;
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
extern unsigned char g_0000000141DD23AA;   // 0x0000000141DD23AA
extern bool g_0000000141DD23A9;   // 0x0000000141DD23A9
inline void** GetInterfaceSlot_14007F880()
{
    if (g_0000000141E51BB0)
    {
        void** (*pfnGet)(void*) = (void** (*)(void*))g_0000000141E51BB0->pRelease;
        return pfnGet(g_000000014189CDE8);
    }
    return ((void**)&g_000000014189CDF8);
}
struct Options_14007F880
{
    unsigned short nUnknown0 : 2;
    unsigned short bExpansion : 1;
    unsigned short nUnknown3 : 13;
};
extern unsigned short g_0000000141C7874C;   // 0x0000000141C7874C
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*);   // 0x000000014020BB70
void sub_000000014007F2D0(void* pUnread, unsigned char nEvent, int nValue);   // 0x000000014007F2D0
void sub_000000014007F3F0(void* pUnread, unsigned char nEvent, unsigned long long nValue);   // 0x000000014007F3F0
void sub_000000014007F5A0(int nPlayer, Unit* pUnit);   // 0x000000014007F5A0

inline int GetStat_14007F880(Unit* pUnit, int nStat)
{
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, 0xC0000, pRecord);
}

// Reports what the player reached: a level, gold, or a monster killed.
// 0x000000014007F880
void sub_000000014007F880(int nPlayer, Unit* pUnit, int nStat, int nValue)
{
    if (!*GetInterfaceSlot_14007F880())
        return;
    if (!g_0000000141DD23AA || !(*(unsigned char*)&g_0000000141DD23A9))
        return;
    if (!pUnit)
        return;
    if (pUnit->dwUnitType == 0)
    {
        switch (nStat)
        {
        case 14:
            sub_000000014007F2D0(nullptr, 4, nValue);
            sub_000000014007F2D0(nullptr, 5, nValue);
            break;
        case 12:
        {
            const unsigned int nLevel = GetStat_14007F880(pUnit, 12);
            sub_000000014007F3F0(nullptr, 12, nLevel);
            if (static_cast<unsigned char>(reinterpret_cast<const Options_14007F880*>(&g_0000000141C7874C)->bExpansion))
                sub_000000014007F3F0(nullptr, 21, nLevel);
            break;
        }
        }
    }
    else if (pUnit->dwUnitType == 1 && pUnit->mode == 0)
    {
        sub_000000014007F2D0(nullptr, 1, 1);
        sub_000000014007F2D0(nullptr, 2, 1);
        sub_000000014007F2D0(nullptr, 3, 1);
        sub_000000014007F5A0(nPlayer, pUnit);
    }
}
