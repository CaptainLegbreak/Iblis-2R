// Runs the reset step, then: with the unit and its player data, enters state 2 in the second mode, sends message 0x38 for it
// and caches the player's unit; otherwise closes the interaction with that unit id. Always true.

extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern int g_0000000141DEBD98;   // 0x0000000141DEBD98
struct Unit;
extern Unit* g_0000000141DEBBE8;   // 0x0000000141DEBBE8
extern int g_PlayerIndex;   // 0x0000000141DD2314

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

// 0x0000000140146200
bool sub_0000000140146200()
{
    sub_00000001401453F0();
    Unit* pUnit = CLIENT_FindUnit(g_0000000141DEBCEC, 1);
    if (pUnit && GetPlayerData(pUnit))
    {
        g_0000000141DEBC34 = 2;
        g_0000000141DEBD98 = 1;
        sub_0000000140090750(11, 0);
        CLIENT_SendCommand(0x38, 2, g_0000000141DEBCEC);
        g_0000000141DEBBE8 = sub_000000014006B290(g_PlayerIndex);
        return true;
    }
    sub_000000014014DB10(g_0000000141DEBCEC);
    return true;
}
