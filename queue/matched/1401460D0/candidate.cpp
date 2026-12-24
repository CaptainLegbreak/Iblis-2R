// Clears any pending entry (closing it when it is still listed), runs the reset step, then: with the player unit and
// its player data, enters state 2, sends message 0x38 for it and caches the player's unit; otherwise drops to state 0
// for that unit id. Always true.
#pragma pack(push, 4)
struct Entry_1405A1630
{
    char pad00[0x0C];
    void* pKey;                                 // 0x0C
    char aUnk14[0x3C - 0x14];
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
extern int g_0000000141DEBD9C;   // 0x0000000141DEBD9C
extern void* g_0000000141DEBDA0;   // 0x0000000141DEBDA0
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern int g_0000000141DEBD98;   // 0x0000000141DEBD98
struct Unit;
extern Unit* g_0000000141DEBBE8;   // 0x0000000141DEBBE8
extern int g_PlayerIndex;   // 0x0000000141DD2314

void SOUNDHDR_GetSoundRecord(Entry_1405A1630* pEntry);   // 0x00000001400EE210
void sub_00000001401453F0();   // 0x00000001401453F0
// iblis: differs called with no argument here; the function ignores its one parameter
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void* GetPlayerData(Unit*); // 0x0000000140236970
void sub_0000000140090750(int, int);   // 0x0000000140090750
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
void sub_0000000140120D50(const void* pPacket, int nSize);   // 0x0000000140120D50
// iblis: differs the same parameters, under the types this unit uses
#pragma pack(push, 1)
struct Packet_140120D50
{
    unsigned char nCommand;
    int nArg1;
    int nArg2;
};
#pragma pack(pop)
inline void CLIENT_SendCommand(unsigned char nCommand, int nArg1, int nArg2)
{
    Packet_140120D50 tPacket;
    tPacket.nCommand = nCommand;
    tPacket.nArg1 = nArg1;
    tPacket.nArg2 = nArg2;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
void sub_000000014014DB10(int nUnitId);   // 0x000000014014DB10
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290

inline Entry_1405A1630** FindEntry_1401460D0(Entry_1405A1630** pp, Entry_1405A1630** ppEnd, void* pKey)
{
    for (; pp != ppEnd; ++pp)
    {
        if ((*pp)->pKey == pKey)
            break;
    }
    return pp;
}

// 0x00000001401460D0
bool sub_00000001401460D0()
{
    if (g_0000000141DEBD9C)
    {
        if (g_0000000141DEBDA0)
        {
            Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
            Entry_1405A1630** ppFound = FindEntry_1401460D0(g_0000000141D23060, ppEnd, g_0000000141DEBDA0);
            if (ppFound != ppEnd)
                SOUNDHDR_GetSoundRecord(*ppFound);
            g_0000000141DEBDA0 = nullptr;
        }
        g_0000000141DEBD9C = 0;
    }
    sub_00000001401453F0();
    Unit* pUnit = CLIENT_FindUnit(g_0000000141DEBCEC, 1);
    if (pUnit && GetPlayerData(pUnit))
    {
        g_0000000141DEBC34 = 2;
        g_0000000141DEBD98 = 0;
        sub_0000000140090750(11, 0);
        CLIENT_SendCommand(0x38, 1, g_0000000141DEBCEC);
        g_0000000141DEBBE8 = sub_000000014006B290(g_PlayerIndex);
        return true;
    }
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
    return true;
}
