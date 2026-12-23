// Iblis-Codex: GAME_UpdateEnvironment (Source/D2Game/GAME/Game.cpp).
#include "D2Assert.h"
#include <cstring>

struct D2DataTablesStrc
{
    char aPad000[0x108];
    int actCount;                              // 0x108
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnk8;                            // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char aPad004[0x124];
    unsigned int secondaryFlags;                 // 0x128
};
struct Environment_140299D60
{
    int nStep;                              // 0x00
    int n04;                                // 0x04
    float fTime;                            // 0x08
    char pad0C[0x20];
    int nUnitsPerDegree;                    // 0x2C
    char pad30[4];
    int bEclipse;                           // 0x34
    int nPrevAngle;                         // 0x38
};
struct D2DrlgActStrc
{
    char aPad00[8];
    Environment_140299D60* pEnvironment;    // 0x08
};
struct D2ClientStrc;
struct D2GameStrc
{
    char aPad000[0x106];
    unsigned char nVersion;                 // 0x106
    char aPad107[0x31];
    D2ClientStrc* pClientList;              // 0x138
    char aPad140[0x50];
    D2DrlgActStrc** actII;                   // 0x190
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    int dwClientState;                      // 0x004
    char aPad008[0x294];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char aPad2A4[4];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char aPad2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    unsigned char nActNo;                     // 0x2E8
    char aPad2E9[0x227];
    unsigned int dwFlags;                   // 0x510
    char aPad514[0x144];
    D2ClientStrc* pListNext;                    // 0x658
};
#pragma pack(push, 1)
struct D2GSPacketSrv53
{
    unsigned char nHeader;                  // 0x00
    int nCycleIndex;                        // 0x01
    int nTicks;                             // 0x05
    unsigned char nEclipse;                 // 0x09
};
#pragma pack(pop)
struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
struct Target_14035EB80;
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
void sub_000000014029A0A0(Environment_140299D60* pEnv, int nAct, float fDelta);   // 0x000000014029A0A0
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014031BC80
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)
__forceinline int ENVIRONMENT_GetAngle(Environment_140299D60* pEnv)
{
    return (int)(pEnv->fTime / (float)pEnv->nUnitsPerDegree);
}
__forceinline bool ENVIRONMENT_UpdateCycleIndex(D2DrlgActStrc* actII, int nAct)
{
    Environment_140299D60* const pEnv = actII->pEnvironment;
    if (!pEnv)
        return false;
    const int n04 = pEnv->n04;
    const int nStep = pEnv->nStep;
    sub_000000014029A0A0(pEnv, nAct, 1.0f);
    if (pEnv->nUnitsPerDegree)
    {
        const int nAngle = ENVIRONMENT_GetAngle(pEnv);
        if (abs(nAngle - pEnv->nPrevAngle) > 16)
        {
            pEnv->nPrevAngle = nAngle;
            return true;
        }
    }
    return n04 != pEnv->n04 || nStep != pEnv->nStep;
}
__forceinline void ENVIRONMENT_GetCycleIndex_Ticks_Eclipse(D2DrlgActStrc* actII, int* pCycleIndex, int* pTicks, int* pEclipse)
{
    D2_ASSERT(actII);
    D2_ASSERT(actII->pEnvironment);
    *pCycleIndex = actII->pEnvironment->nStep;
    *pTicks = (int)actII->pEnvironment->fTime;
    *pEclipse = actII->pEnvironment->bEclipse;
}
__forceinline void UNITS_SetFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}
__forceinline void UNITS_RefreshInventory(D2UnitStrc* pUnit)
{
    sub_00000001402AA2B0(pUnit);
    UNITS_SetFlag(pUnit, 1);
    if (pUnit->dwUnitType == 0)
        UNITS_SetFlag(pUnit, 2);
}
__forceinline void D2GAME_SendPacket0x53(D2ClientStrc* pClient, const D2GSPacketSrv53& tPacket)
{
    unsigned char abPacket[sizeof(D2GSPacketSrv53)];
    memcpy(abPacket, &tPacket, sizeof(abPacket));
    sub_000000014035FA10(reinterpret_cast<Target_14035EB80*>(pClient));
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(abPacket), reinterpret_cast<const char*>(abPacket) + sizeof(abPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

// Moves every act's time of day on and tells the clients in an act whose light has changed.
// 0x000000014030BB70
void sub_000000014030BB70(D2GameStrc* pGame)
{
    for (int i = 0; i < GetDataTables(pGame->nVersion)->actCount; ++i)
    {
        if (pGame->actII[i] && ENVIRONMENT_UpdateCycleIndex(pGame->actII[i], i))
        {
            int nCycleIndex;
            int nTicks;
            int nEclipse;
            ENVIRONMENT_GetCycleIndex_Ticks_Eclipse(pGame->actII[i], &nCycleIndex, &nTicks, &nEclipse);
            D2GSPacketSrv53 tPacket;
            tPacket.nHeader = 0x53;
            tPacket.nCycleIndex = nCycleIndex;
            tPacket.nTicks = nTicks;
            tPacket.nEclipse = nEclipse;
            for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
            {
                D2UnitStrc* const pPlayer = CLIENTS_GetPlayerFromClient(pClient);
                if (pPlayer)
                {
                    sub_000000014031BC80(pGame, pPlayer, 0);
                    UNITS_RefreshInventory(pPlayer);
                    if (pClient->dwClientState == 4 && pClient->nActNo == i)
                        D2GAME_SendPacket0x53(pClient, tPacket);
                }
            }
        }
    }
}
