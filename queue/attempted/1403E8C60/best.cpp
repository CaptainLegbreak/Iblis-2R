#include "D2Assert.h"

struct D2DataTablesStrc;
struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ActiveRoomStrc;
struct D2ClientStrc;

struct D2CoordStrc
{
    int nX;                                 // 0x000
    int nY;                                 // 0x004
};

struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
};

struct D2StaticPathStrc
{
    char p000[0x10];
    D2CoordStrc tCoord;                     // 0x010
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
    char p018[0xC];
    D2SeedStrc pSeed;                       // 0x024
    unsigned char nFX;                      // 0x02C
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1];
    int dwLadder;                           // 0x108
    char p10C[0x64];
    int dwGameFrame;                        // 0x170
    char p174[0xC];
    D2DrlgActStrc* pAct[5];                 // 0x180
    char p1A8[0x2030];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int nAnimMode;                          // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x72];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x18];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
    };
    unsigned short nMessageIndex;           // 0x030
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pData);
};

extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSound, D2UnitStrc* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundUnit;
    pUnit->nSoundId = nSound;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

template <typename T>
inline void CLIENTS_SendPacket(D2ClientStrc* pClient, T* pPacket)
{
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket + 1) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}

#pragma pack(push, 1)
struct D2GSPacketSrv5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nNewState;                // 0x03
    unsigned short unk0x04;                 // 0x04
};
struct D2GSPacketSrv61
{
    unsigned char nHeader;                  // 0x00
    unsigned char nAct;                     // 0x01
};
#pragma pack(pop)
struct D2ObjOperateStrc
{
    D2GameStrc* pGame;                      // 0x000
    D2UnitStrc* pObject;                    // 0x008
    D2UnitStrc* pPlayer;                    // 0x010
};
struct D2DrlgLevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p000[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x090
};
struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
};
struct Record14029FB60
{
    char p000[0xF4];
    unsigned char nWaypoint;                // 0x0F4
};
struct D2DataTablesStrc
{
    char p000[0x1488];
    int nLevelsCount;                       // 0x1488
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
void sub_0000000140302C80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLevel, int nTile);   // 0x0000000140302C80
void sub_00000001403130A0(D2ClientStrc* pClient, void* pUnused, unsigned char nType, unsigned int nArg, D2BitBufferStrc* pQuestFlags);   // 0x00000001403130A0
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
void* sub_00000001402EFE20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001402EFE20
void sub_0000000140299380(unsigned short* pFlags, unsigned short nFlag);   // 0x0000000140299380

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline void CLIENTS_SendPacket5D(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket)
{
    D2GSPacketSrv5D tPacket = *pPacket;
    CLIENTS_SendPacket(pClient, &tPacket);
}

inline void WAYPOINTS_ActivateLevel(D2GameStrc* pGame, D2UnitStrc* pUnit, int nLevelId)
{
    if (nLevelId >= DATATBLS_GetTables(pGame->nItemsTxtVersion)->nLevelsCount)
        return;
    Record14029FB60* pRecord = sub_0000000140257E10(pGame->nItemsTxtVersion, nLevelId);
    if (!pRecord)
        return;
    const unsigned short nWaypoint = pRecord->nWaypoint;
    if (nWaypoint != 0xFF)
        sub_0000000140299380(static_cast<unsigned short*>(sub_00000001402EFE20(pGame, pUnit)), nWaypoint);
}

// Operates the portal to the fifth act: opens the act for the player and takes them there, or says that it can't.
// 0x00000001403E8C60
int OBJECTS_OperateFunction_LastPortal(D2ObjOperateStrc* pOp)
{
    if (!pOp->pObject || pOp->pObject->nAnimMode != 2)
        return 0;
    if (pOp->pGame->nItemsTxtVersion != 1)
    {
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pOp->pGame, pOp->pPlayer);
        if ((QUESTRECORD_GetQuestState(pQuestFlags, 26, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 26, 13))
            && DATATBLS_GetActFromLevel(pOp->pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->pPlayer))) == 3)
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 28, 0))
            {
                QUESTRECORD_SetQuestState(pQuestFlags, 28, 0);
                QUESTRECORD_SetQuestState(pQuestFlags, 28, 13);
                D2ClientStrc* pClient = UNITS_GetClient(pOp->pPlayer);
                D2GSPacketSrv5D tPacket = {};
                tPacket.nHeader = 0x5D;
                tPacket.nQuestId = 23;
                tPacket.nFlags = 2;
                CLIENTS_SendPacket5D(pClient, &tPacket);
                D2GSPacketSrv61 tActPacket;
                tActPacket.nHeader = 0x61;
                tActPacket.nAct = 5;
                CLIENTS_SendPacket(pClient, &tActPacket);
            }
            sub_0000000140302C80(pOp->pGame, pOp->pPlayer, 109, 5);
            D2UnitStrc* pPlayer = pOp->pPlayer;
            D2BitBufferStrc* pPlayerFlags = sub_00000001402C4E80(pOp->pGame, pPlayer);
            // the second argument is never read and the link removed it, so its value here is not known
            sub_00000001403130A0(UNITS_GetClient(pPlayer), nullptr, 6, 0, pPlayerFlags);
            WAYPOINTS_ActivateLevel(pOp->pGame, pOp->pPlayer, 109);
            return 1;
        }
    }
    SUNIT_AttachSound(pOp->pPlayer, 20, pOp->pPlayer);
    return 0;
}
