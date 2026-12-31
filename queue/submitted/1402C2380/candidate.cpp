// iblis: std:c++17
#include "D2Assert.h"
#include <cstring>

struct D2ClientStrc;
struct List_1401F7C30;
struct StatList;
struct StatRecord;
struct Game;
struct Target_140313930;
struct Record_140311430;
struct PetData
{
    unsigned int dwFlags;                   // 0x00
    unsigned int id;                        // 0x04
    char pad08[0x10];
    PetData* next;                         // 0x18
};
struct PetList
{
    PetData* first;                        // 0x00
    int nCount;                             // 0x08
    char pad0C[0x14];
};
struct PlayerPets
{
    PetList* lists;                        // 0x00
};
struct PlayerData
{
    char pad00[0x98];
    PlayerPets* pets;                      // 0x98
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int mode;                               // 0x00C
    PlayerData* pPlayerData;                // 0x010
    char pad018[0x70];
    StatList* stats;                    // 0x088
    char pad090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char pad12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char pad160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct Platform_1402C2380
{
union { unsigned int nCode; char aCode[4]; };   // 0x00
    Platform_1402C2380() {}
    Platform_1402C2380(char c3, char c2, char c1, char c0) { aCode[3] = c3; aCode[2] = c2; aCode[1] = c1; aCode[0] = c0; }
};
struct Voice_1402C2380
{
    Platform_1402C2380 tPlatform;           // 0x00
    char szName[0x80];                      // 0x04
};
struct IGameEvents_1402C2380
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    // slot 4: a player has entered the game
    virtual void EnterGame(int nServerGameId, unsigned long long n10, const char* szName, unsigned short nClass, unsigned short nLevel, unsigned short w0E, unsigned long long n18, unsigned int tPlatform, unsigned long long n20, bool bHost);
};
struct EventsPtr_1402C2380
{
    IGameEvents_1402C2380* p;               // 0x00
    IGameEvents_1402C2380* operator->() const { return p; }
};
struct D2DrlgActStrc;
struct D2GameStrc
{
    char pad0000[8];
    unsigned short nServerGameId;           // 0x0008
    char pad000A[0x106 - 0xA];
    unsigned char version;                  // 0x0106
    char pad0107[9];
    unsigned long long n110;                // 0x0110: the host's account
    char pad0118[0x20];
    D2ClientStrc* pClientList;              // 0x0138
    char pad0140[0x50];
    D2DrlgActStrc** actII;                  // 0x0190
    char pad0198[0x2230 - 0x198];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char pad4630[0x5658 - 0x3630];
    unsigned int dwGameFlags;               // 0x5658
    char pad565C[0x5800 - 0x565C];
    unsigned long long nLastSaveTime;       // 0x5800
    char pad5808[0x17654 - 0x5808];
    int n17654;                             // 0x17654
    char pad17658[0x17744 - 0x17658];
    Voice_1402C2380 aVoice[4];              // 0x17744
    char pad17954[0x17B08 - 0x17954];
    EventsPtr_1402C2380 pEvents;         // 0x17B08
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    int nState;                             // 0x004
    char pad008[4];
    unsigned char nClassId;                   // 0x00C
    char pad00D;
    unsigned short w0E;                     // 0x00E
    unsigned long long p10;                 // 0x010
    unsigned long long n18;                 // 0x018
    unsigned long long p20;                 // 0x020
    Platform_1402C2380 n28;           // 0x028: the platform it plays on
    char szName[0x240];                     // 0x02C
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char pad274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char pad280[0x30];
    D2GameStrc* pGame;                      // 0x2B0
    unsigned char nActNo;                   // 0x2B8
    char pad2B9[7];
    List_1401F7C30* pRoom;                  // 0x2C0
    char pad2C8[0x4E0 - 0x2C8];
    unsigned int dwFlags;                   // 0x4E0
    char pad4E4[0x628 - 0x4E4];
    D2ClientStrc* pListNext;                // 0x628
};
#pragma pack(push, 1)
struct ClientEventPacket_1402C1710
{
    unsigned char nId;                      // 0x00
    unsigned char nSize;                    // 0x01
    unsigned char nEvent;                   // 0x02
    int nUnitId;                            // 0x03
    unsigned char b07;                      // 0x07
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned short w20;                     // 0x20
};
struct VoicePacket_1402C2380
{
    unsigned char nId;                      // 0x00
    char szName[0x80];                      // 0x01
};
struct StatePacket_1402C2380
{
    unsigned char nId;                      // 0x00
    int nValue;                             // 0x01
};
#pragma pack(pop)
struct Range_140313930
{
    const void* pBegin;                     // 0x00
    const void* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nClientId, const Range_140313930* pRange);   // slot 5
    virtual void Disconnect(int nClientId);                            // slot 6
};
struct Tables
{
    char pad0000[0x12E0];
    int nPetTypeCount;                      // 0x12E0
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern char g_0000000141915830[];   // 0x0000000141915830
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();   // 0x000000014154E448
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_00000001402C9DD0(D2GameStrc* pGame);   // 0x00000001402C9DD0
void CLIENTS_SynchronizePlayer(D2GameStrc* pGame, D2ClientStrc* pClient);   // 0x00000001402E9C40
int sub_00000001401F7C30(List_1401F7C30* pList);   // 0x00000001401F7C30
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void ITEMMODE_RecalcEquippedItemStates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402D2280
void sub_00000001402BF350(...);   // 0x00000001402BF350
void sub_00000001402C0D60(D2GameStrc* pGame, D2ClientStrc* pClient);   // 0x00000001402C0D60
void sub_000000014032D800(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x000000014032D800
void sub_00000001403337E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403337E0
void PLAYERPETS_HandlePetDeath(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet);   // 0x0000000140318120
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_00000001402F48B0(Target_140313930* pClient, const Record_140311430* pPacket);   // 0x00000001402F48B0
bool sub_00000001402EE7A0(Game* game);   // 0x00000001402EE7A0
void sub_000000014030F130(Target_140313930* pClient);   // 0x000000014030F130
int ClientAddPlayerToGame(D2ClientStrc* pClient, D2GameStrc* pGame);   // 0x00000001402E8140
void sub_00000001402ED5D0(D2GameStrc* pGame, unsigned char nAct);   // 0x00000001402ED5D0
struct Source;
struct Holder;
void sub_00000001402ED3E0(Source* pSource, Target_140313930* pTarget);   // 0x00000001402ED3E0
void CLIENTS_SpawnPlayer(D2ClientStrc* pClient, D2UnitStrc* pPlayer, D2GameStrc* pGame);   // 0x00000001402E7C30
void sub_00000001402ED500(Holder* pHolder, Target_140313930* pTarget);   // 0x00000001402ED500
extern const char g_0000000141644F30[];   // 0x0000000141644F30

static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient, bool bNoLookUp)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bNoLookUp)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
inline Target_140313930* AsTarget(D2ClientStrc* pClient)
{
    return reinterpret_cast<Target_140313930*>(pClient);
}
inline IEventSink_140313930* GetNetwork()
{
    return reinterpret_cast<IEventSink_140313930*>(g_0000000141915830);
}
template <class T> inline void SendPacket(D2ClientStrc* pClient, const T& tPacket)
{
    sub_00000001403147B0(AsTarget(pClient));
    Range_140313930 tRange = { &tPacket, &tPacket + 1 };
    GetNetwork()->Send(pClient->nClientId, &tRange);
}
inline void SendHeader(D2ClientStrc* pClient, unsigned char nId)
{
    unsigned char aMessage[1] = { nId };
    SendPacket(pClient, aMessage);
}
inline void SendClientEvent(D2ClientStrc* pClient, ClientEventPacket_1402C1710* pPacket)
{
    ClientEventPacket_1402C1710 tPacket = *pPacket;
    SendPacket(pClient, tPacket);
}
inline void SendState(D2ClientStrc* pClient)
{
    StatePacket_1402C2380 tPacket;
    tPacket.nId = 0x79;
    tPacket.nValue = 2;
    SendPacket(pClient, tPacket);
}
inline void SendByte(int nClientId, unsigned char nMessage)
{
    unsigned char aMessage[1] = { nMessage };
    Range_140313930 tRange = { aMessage, aMessage + 1 };
    GetNetwork()->Send(nClientId, &tRange);
}
inline void DropConnection(D2ClientStrc* pClient)
{
    const int nClientId = pClient->nClientId;
    SendByte(nClientId, 0xB0);
    GetNetwork()->Disconnect(nClientId);
}
inline void GAME_SendToClients(D2GameStrc* pGame, const void* pPacket)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
        if (pClient->nState == 4)
            sub_00000001402F48B0(AsTarget(pClient), static_cast<const Record_140311430*>(pPacket));
}
inline int DATATBLS_GetPetTypeCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nPetTypeCount;
}
inline PlayerData* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
inline D2UnitStrc* GAME_GetMonster(D2GameStrc* pGame, unsigned int nUnitId)
{
    D2UnitStrc** ppBucket = sub_000000014032BC10(1, pGame, nUnitId);
    if (ppBucket)
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
            if (pUnit->dwUnitId == nUnitId)
                return pUnit;
    return nullptr;
}
inline PetList* PLAYERPETS_GetList(D2GameStrc* pGame, PlayerData* pData, int nType)
{
    if (nType >= 0 && nType < DATATBLS_GetPetTypeCount(pGame->version))
    {
        PlayerPets* pPets = pData->pets;
        if (pPets)
            return &pPets->lists[nType];
    }
    return nullptr;
}
inline D2UnitStrc* PLAYERPETS_GetFirstPetByType(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nType, int bIncludeDead)
{
    PlayerData* pData = UNITS_GetPlayerData(pPlayer);
    if (pData)
    {
        PetList* pList = PLAYERPETS_GetList(pGame, pData, nType);
        if (pList)
        {
            PetData* pPet = pList->first;
            for (; pPet; pPet = pPet->next)
                if (bIncludeDead || !(pPet->dwFlags & 1))
                    break;
            if (pPet)
                return GAME_GetMonster(pGame, pPet->id);
        }
    }
    return nullptr;
}
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        if (pUnit->mode == 0 || pUnit->mode == 17)
            return 1;
        return 0;
    case 1:
        if (pUnit->mode == 0 || pUnit->mode == 12)
            return 1;
        return 0;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}
inline int UNITS_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return BaseStat(pUnit->stats, nStat << 16, pRecord);
}
inline bool operator==(const Platform_1402C2380& tLeft, const Platform_1402C2380& tRight)
{
    return tLeft.nCode == tRight.nCode;
}
inline bool PLATFORM_CanTalk(const Platform_1402C2380& tLeft, const Platform_1402C2380& tRight)
{
    const Platform_1402C2380 tPS4(0, 'P', 'S', '4');
    const Platform_1402C2380 tPS5(0, 'P', 'S', '5');
    const Platform_1402C2380 tXboxOne('X', 'O', 'N', 'E');
    const Platform_1402C2380 tXbox(0, 'X', 'B', 'X');
    bool bPlayStation = (tLeft == tPS4 || tLeft == tPS5) && (tRight == tPS4 || tRight == tPS5);
    bool bXbox = (tLeft == tXboxOne || tLeft == tXbox) && (tRight == tXboxOne || tRight == tXbox);
    return bPlayStation || bXbox || tLeft == tRight;
}

template <unsigned long long N> inline void CopyText(char (&szDest)[N], const char* szSource)
{
    const unsigned long long nSource = strlen(szSource);
    const unsigned long long nLength = nSource < N - 1 ? nSource : N - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;

}
inline const char* GAME_GetVoiceName(D2GameStrc* pGame, int nVoice)
{
    return pGame->aVoice[nVoice].szName;
}
inline const Platform_1402C2380& GAME_GetVoicePlatform(D2GameStrc* pGame, int nVoice)
{
    return pGame->aVoice[nVoice].tPlatform;
}
inline void SendVoiceName(D2GameStrc* pGame, D2ClientStrc* pClient)
{
    VoicePacket_1402C2380 tPacket = {};
    tPacket.nId = 0x84;
    for (int i = 0; i < 4u; ++i)
    {
        if (PLATFORM_CanTalk(GAME_GetVoicePlatform(pGame, i), pClient->n28))
        {
            if (strlen(GAME_GetVoiceName(pGame, i)))
            {
                CopyText(tPacket.szName, GAME_GetVoiceName(pGame, i));
                SendPacket(pClient, tPacket);
            }
            break;
        }
    }
}
inline void GAME_LoadAct(D2GameStrc* pGame, unsigned char nAct)
{
    if (!pGame->actII[nAct])
        sub_00000001402ED5D0(pGame, nAct);
}
inline void GAME_CallPlayers(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer);
    sub_000000014032D800(pGame, reinterpret_cast<void (*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001403337E0), pPlayer);
}

// Moves a game's clients on: saves the players every five minutes, adds the players of the clients that have joined, and
// starts the act for the clients that have loaded it.
// 0x00000001402C2380
void sub_00000001402C2380(D2GameStrc* pGame)
{
    int bSave = 0;
    if (pGame->nLastSaveTime)
    {
        long long nElapsed = GetTickCount64() - pGame->nLastSaveTime;
        if (nElapsed > 300000)
            bSave = 1;
    }
    else
    {
        pGame->nLastSaveTime = GetTickCount64();
    }
    if (bSave)
    {
        for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
        {
            if (CLIENTS_GetPlayer(pClient, false))
            {
                sub_00000001402C9DD0(pGame);
                pGame->nLastSaveTime = GetTickCount64();
                break;
            }
        }
    }
    D2ClientStrc* pNext;
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pNext)
    {
        pNext = pClient->pListNext;
        switch (pClient->nState)
        {
        case 1:
            if (!CLIENTS_GetPlayer(pClient, false) && (pClient->dwFlags & 8))
            {
                if (!ClientAddPlayerToGame(pClient, pGame))
                {
                    const unsigned char nAct = pClient->nActNo;
                    if (!pGame->actII[nAct])
                        sub_00000001402ED5D0(pGame, nAct);

                    sub_00000001402ED3E0(reinterpret_cast<Source*>(pGame), AsTarget(pClient));
                    pClient->nState = 2;
                    CLIENTS_SpawnPlayer(pClient, CLIENTS_GetPlayer(pClient, true), pGame);
                    sub_00000001402ED500(reinterpret_cast<Holder*>(pGame->actII[pClient->nActNo]), AsTarget(pClient));
                    CLIENTS_SynchronizePlayer(pGame, pClient);
                    pClient->nState = 3;
                    pGame->dwGameFlags &= ~0x20000u;
                }
                else
                {
                    pClient->nState = 2;
                    DropConnection(pClient);
                }
            }
            break;
        case 4:
            CLIENTS_SynchronizePlayer(pGame, pClient);
            break;
        case 5:
            CLIENTS_SynchronizePlayer(pGame, pClient);
            if (sub_00000001401F7C30(pClient->pRoom))
            {
                SendHeader(pClient, 4);
                pClient->nState = 4;
                D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, false);
                if (pPlayer)
                    ITEMMODE_RecalcEquippedItemStates(pGame, pPlayer, 1);
            }
            break;
        case 3:
            CLIENTS_SynchronizePlayer(pGame, pClient);
            if (sub_00000001401F7C30(pClient->pRoom) && CLIENTS_GetPlayer(pClient, false))
            {
                sub_00000001402BF350(6, g_0000000141644F30, pClient->nClientId, pClient->szName);
                SendHeader(pClient, 4);
                pClient->nState = 4;
                D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, false);
                if (pPlayer)
                    ITEMMODE_RecalcEquippedItemStates(pGame, pPlayer, 1);
                sub_00000001402C0D60(pGame, pClient);
                SendVoiceName(pGame, pClient);
                GAME_CallPlayers(pGame, CLIENTS_GetPlayer(pClient, true));
                D2UnitStrc* pPet = PLAYERPETS_GetFirstPetByType(pGame, pPlayer, 7, 1);
                if (pPet && UNITS_IsDead(pPet))
                    PLAYERPETS_HandlePetDeath(pGame, pPlayer, pPet);
                D2UnitStrc* pEntered = CLIENTS_GetPlayer(pClient, false);
                if (pEntered)
                    pGame->pEvents->EnterGame(pGame->nServerGameId, pClient->p10, pClient->szName, pClient->nClassId, UNITS_GetBaseStat(pEntered, 12), pClient->w0E, pClient->n18, pClient->n28.nCode, pClient->p20, pClient->n18 == pGame->n110);
                ClientEventPacket_1402C1710 tPacket = {};
                tPacket.nId = 0x5A;
                tPacket.nSize = 2;
                tPacket.nEvent = 4;
                tPacket.nUnitId = 0;
                tPacket.n18 = pClient->p10;
                tPacket.n08 = pClient->n18;
                GAME_SendToClients(pGame, &tPacket);
                if (sub_00000001402EE7A0(reinterpret_cast<Game*>(pGame)))
                    sub_000000014030F130(AsTarget(pClient));
                SendState(pClient);
                if (pGame->n17654 == 1 || pGame->n17654 == 2)
                {
                    tPacket = ClientEventPacket_1402C1710();
                    tPacket.nId = 0x5A;
                    tPacket.nSize = 0x12;
                    tPacket.nEvent = 4;
                    tPacket.nUnitId = 5;
                    SendClientEvent(pClient, &tPacket);
                }
            }
            break;
        }
    }
}
