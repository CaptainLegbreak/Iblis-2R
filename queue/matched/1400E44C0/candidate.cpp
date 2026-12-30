struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
extern int g_0000000141D256C8;   // 0x0000000141D256C8
extern int g_0000000141D25690;   // 0x0000000141D25690
extern int g_0000000141D25698;   // 0x0000000141D25698
extern unsigned long long g_0000000141D25700;   // 0x0000000141D25700
extern int g_0000000141DEBE38;   // 0x0000000141DEBE38
extern bool g_0000000141DEBE22;   // 0x0000000141DEBE22
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
void sub_00000001400DCEF0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400DCEF0
// iblis: differs this unit declares it on its own view of the same types

#pragma pack(push, 1)
struct Packet_1400E44C0
{
    unsigned char nId;                      // 0x00
    unsigned char nEvent;                   // 0x01
    int nPlayerId;                          // 0x02
};
#pragma pack(pop)

void sub_000000014015A320();   // 0x000000014015A320
void sub_000000014015C570();   // 0x000000014015C570
void sub_000000014015DC10();   // 0x000000014015DC10
void sub_000000014015DCF0(const Packet_1400E44C0* pPacket);   // 0x000000014015DCF0
void sub_000000014015E130();   // 0x000000014015E130
void sub_000000014015D7E0(Unit* pUnit);   // 0x000000014015D7E0
void sub_000000014015E570(int nValue);   // 0x000000014015E570
void sub_0000000140160010();   // 0x0000000140160010

static __forceinline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
static __forceinline int GetTradePartner() { return g_0000000141D25698 ? g_0000000141D25698 : g_0000000141D25690; }
static __forceinline void CloseForEvent(const Packet_1400E44C0* pPacket)
{
    switch (pPacket->nEvent)
    {
    case 2:
    case 3:
    case 4:
        sub_000000014015A320();
        break;
    }
}
static __forceinline void Accept(const Packet_1400E44C0* pPacket)
{
    sub_000000014015D7E0(CLIENT_FindUnit(g_0000000141D256C8, 0));
    g_0000000141DEBE38 = 0;
    sub_0000000140160010();
    g_0000000141D25700 = 0;
    sub_00000001400DCEF0(g_0000000141E076B0, 0xF2D7CF8E9CC08212ull, &g_0000000141DEBE22);
    CloseForEvent(pPacket);
    g_0000000141DEBE38 = 0;
    sub_000000014015E570(1);
}
static __forceinline void Refuse(const Packet_1400E44C0* pPacket)
{
    g_0000000141DEBE38 = 0;
    sub_000000014015C570();
    sub_000000014015DC10();
    CloseForEvent(pPacket);
}
static __forceinline void Withdraw(const Packet_1400E44C0* pPacket)
{
    if (GetTradePartner() == pPacket->nPlayerId)
    {
        g_0000000141DEBE38 = 0;
        sub_000000014015E130();
        sub_000000014015C570();
        sub_000000014015DC10();
        CloseForEvent(pPacket);
    }
}

// The server's word on a trade: asked, taken back, agreed or refused.
// 0x00000001400E44C0
void sub_00000001400E44C0(const Packet_1400E44C0* pPacket)
{
    switch (pPacket->nEvent)
    {
    case 1:
        sub_000000014015DCF0(pPacket);
        break;
    case 2:
        Withdraw(pPacket);
        break;
    case 3:
        Accept(pPacket);
        break;
    case 4:
        Refuse(pPacket);
        break;
    }
}
