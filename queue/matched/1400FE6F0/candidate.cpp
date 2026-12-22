struct StatList;
struct StatRecord;
struct Record_1400F94C0;
struct Spend_1400FE6F0
{
    int nAmount;                            // 0x00
    unsigned int nTick;                     // 0x04
    bool bPending;                          // 0x08
};
struct Spends_1400FE6F0
{
    Spend_1400FE6F0 aSpends[16];            // 0x00
    int nFirst;                             // 0xC0
};
struct PlayerData_1400FE6F0
{
    char aUnk000[0x218];
    Spends_1400FE6F0* pSpends;              // 0x218
};
struct Unit
{
    unsigned char aUnk000[0x10];
    PlayerData_1400FE6F0* pPlayerData;      // 0x010
    unsigned char aUnk018[0x70];
    StatList* stats;                        // 0x088
    unsigned char aUnk090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned int g_0000000141EC1638;   // 0x0000000141EC1638
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStats, int nStat, StatRecord* pRecord);   // 0x0000000140250F10

inline int GetStat(Unit* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, nStat << 16, (StatRecord*)pRecord);
}
void sub_0000000140254410(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410

#pragma pack(push, 1)
struct Packet_1400FE6F0
{
    unsigned char nId;                      // 0x00
    unsigned int nTick;                     // 0x01
};
#pragma pack(pop)

inline const int& Max(const int& a, const int& b) { return a > b ? a : b; }

// Takes the server's tick and drops the pending mana costs older than 800 from the player's mana.
// 0x00000001400FE6F0
void sub_00000001400FE6F0(const Packet_1400FE6F0* pPacket)
{
    unsigned int nTick = pPacket->nTick;
    g_0000000141EC1638 = nTick;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    Spends_1400FE6F0* pSpends = pPlayer->pPlayerData->pSpends;
    int nOld = GetStat(pPlayer, 8);
    int nNew = nOld;
    for (int i = 0; i < 16; ++i)
    {
        Spend_1400FE6F0& tSpend = pSpends->aSpends[(i + pSpends->nFirst) % 16];
        if (tSpend.nTick + 800 >= nTick)
            break;
        if (tSpend.bPending)
        {
            nNew -= tSpend.nAmount;
            tSpend.bPending = false;
        }
    }
    nNew = Max(nNew, 0);
    if (nNew != nOld)
        sub_0000000140254410(pPlayer, 8, nNew, 0);
}
