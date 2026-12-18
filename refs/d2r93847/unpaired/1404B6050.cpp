// 0x00000001404B6050  delayed run of a service confirmation (packet 0x2E), from the player's task queue
// mxl2012-d2r: "Service confirmation (server): packet 0x2e: 0x4ae280 -> 0x4fc230(game, player, packet, delayed);
// delayed run from the task 0x4b6050".
// iblis: std:c++17

struct D2GameStrc;
struct D2UnitStrc;

struct D2GSPacketClt2EStrc
{
    unsigned char nHeader;
};

struct D2DelayedServiceTaskStrc
{
    char _unk0x00[0x8];
    int nPlayerGUID;                                 // +0x08
    D2GameStrc* pGame;                               // +0x10
    D2GSPacketClt2EStrc tPacket;                     // +0x18
};

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void sub_00000001404FC230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2GSPacketClt2EStrc* pPacket, bool bDelayed);   // 0x00000001404FC230

// 0x00000001404B6050
void sub_00000001404B6050(D2DelayedServiceTaskStrc* pTask, const bool* pRun)
{
    const bool bRun = *pRun;
    D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pTask->pGame, 0, pTask->nPlayerGUID);
    if (pPlayer && bRun)
    {
        sub_00000001404FC230(pTask->pGame, pPlayer, &pTask->tPacket, true);
    }
}
