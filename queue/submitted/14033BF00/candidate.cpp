// Adapted from Iblis-Codex ACT5Q2_Callback11_ScrollMessage (1.14d) and D2MOO's a5q2.cpp (MIT).
// iblis: std:c++17
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2ClientStrc
{
    int nClientId;                                // 0x000
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2GameStrc;
struct Owner_14031C510;

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    void* unk0x08;
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    void* unk0x20;
    unsigned short nNPCNo;                  // 0x28
    char unk0x2A[0x06];
    unsigned short nMessageIndex;           // 0x30
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                   // 0x00
    unsigned short nGUIDCount;        // 0x80
};
struct D2Act5Quest2Strc
{
    char unk0x00[0x84];
    unsigned char bQualKehkActivated;       // 0x84
    char unk0x85[0x143];
};
struct Owner_14031C510
{
    int nQuestId;                           // 0x00
    int unk0x04;
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x04];
    unsigned char fState;                   // 0x14
    char unk0x15[0x07];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x03];
    D2Act5Quest2Strc tQuestDataEx;          // 0x20
    D2QuestGUIDStrc tQuestPlayerGUIDs;      // 0x1E8
    char unk0x26C[0x04];
    void (*pfCallback[15])(Owner_14031C510*, D2QuestArgStrc*);   // 0x270
    void* unk0x2E8;
    int nKind;                       // 0x2F0
    char unk0x2F4[0x14];
    void (*pfSeqFilter)(Owner_14031C510*);  // 0x308
};
typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

const unsigned int g_dwBitMasks[32] = {
    0x00000001u, 0x00000002u, 0x00000004u, 0x00000008u, 0x00000010u, 0x00000020u, 0x00000040u, 0x00000080u,
    0x00000100u, 0x00000200u, 0x00000400u, 0x00000800u, 0x00001000u, 0x00002000u, 0x00004000u, 0x00008000u,
    0x00010000u, 0x00020000u, 0x00040000u, 0x00080000u, 0x00100000u, 0x00200000u, 0x00400000u, 0x00800000u,
    0x01000000u, 0x02000000u, 0x04000000u, 0x08000000u, 0x10000000u, 0x20000000u, 0x40000000u, 0x80000000u,
};   // 0x0000000141578EC0
const unsigned int g_dwInvBitMasks[32] = {
    0xFFFFFFFEu, 0xFFFFFFFDu, 0xFFFFFFFBu, 0xFFFFFFF7u, 0xFFFFFFEFu, 0xFFFFFFDFu, 0xFFFFFFBFu, 0xFFFFFF7Fu,
    0xFFFFFEFFu, 0xFFFFFDFFu, 0xFFFFFBFFu, 0xFFFFF7FFu, 0xFFFFEFFFu, 0xFFFFDFFFu, 0xFFFFBFFFu, 0xFFFF7FFFu,
    0xFFFEFFFFu, 0xFFFDFFFFu, 0xFFFBFFFFu, 0xFFF7FFFFu, 0xFFEFFFFFu, 0xFFDFFFFFu, 0xFFBFFFFFu, 0xFF7FFFFFu,
    0xFEFFFFFFu, 0xFDFFFFFFu, 0xFBFFFFFFu, 0xF7FFFFFFu, 0xEFFFFFFFu, 0xDFFFFFFFu, 0xBFFFFFFFu, 0x7FFFFFFFu,
};   // 0x0000000141578E10
extern const int g_0000000141902AE0[3];   // 0x0000000141902AE0

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same object under the type this unit uses
void sub_0000000140281390(D2BitBufferStrc* pQuestFlags, int nQuest);   // 0x0000000140281390
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs the same object under the type this unit uses
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(Owner_14031C510* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void QUESTS_UnitIterate(Owner_14031C510* pQuestData, int nState, void* pUnit, SUNIT_IterateCallback pfCallback, char bIterate);   // 0x000000014031C510
D2UnitStrc* sub_000000014031E2A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode, int nLevel, int nQuality, int bDroppable);   // 0x000000014031E2A0
// iblis: differs the same object under the type this unit uses
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
int sub_000000014033BE50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014033BE50
// iblis: differs the same object under the type this unit uses
int sub_000000014033BD60(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014033BD60
// iblis: differs the same object under the type this unit uses

struct IEventSink_140311430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, struct StringRange_140311430* pData);
};
struct StringRange_140311430
{
    const char* pBegin;
    const char* pEnd;
};
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

struct D2GSPacketSrv5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nUnused;                  // 0x03
    unsigned short nTimer;                  // 0x04
};

__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

__forceinline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] &= g_dwInvBitMasks[nBit & 7];
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    unsigned int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->id;
    return nUnitId;
}

inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID)
{
    if (pQuestGUID->nGUIDCount >= 32)
        return;
    for (int i = 0; i < pQuestGUID->nGUIDCount; ++i)
    {
        if (pQuestGUID->dwPlayerGUIDs[i] == nPlayerGUID)
            return;
    }
    pQuestGUID->dwPlayerGUIDs[pQuestGUID->nGUIDCount++] = nPlayerGUID;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0)
        return pPlayer->pPlayerData->pClient;
    return nullptr;
}

inline void CLIENTS_SendPacket5D(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket)
{
    D2GSPacketSrv5D tPacket = *pPacket;
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140311430 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket + 1) };
        reinterpret_cast<IEventSink_140311430*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}

// Quest dialogue: Qual-Kehk starts the rescue of his men and gives the runes for it, three at most.
// 0x000000014033BF00
void ACT5Q2_Callback11_ScrollMessage(Owner_14031C510* pQuestData, D2QuestArgStrc* p_pQuestArg)
{
    D2QuestArgStrc*& pQuestArg = p_pQuestArg;   // non-original: read through a reference, for the register and home-slot order
    D2Act5Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo != 515)
        return;

    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestData->pGame, pQuestArg->pPlayer);
    if (nMessageIndex == 20096)
    {
        pQuestDataEx->bQualKehkActivated = 1;
        QUESTS_SetState_Inline(pQuestData, 2);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014033BE50);
        sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 20110)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nKind, 1) == 1)
        {
            bool bRewardGranted = false;
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nKind, 13))
            {
                if (pQuestData->fState != 5)
                {
                    QUESTS_SetState_Inline(pQuestData, 5);
                    pQuestData->pfSeqFilter(pQuestData);
                    pQuestData->nStatusFlags = 0;
                    QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_000000014033BD60, 0);
                }
                pQuestData->pfCallback[2] = nullptr;
            }

            int nRewards = 3;
            if (QUESTRECORD_GetQuestState(pQuestFlags, 36, 6))
                nRewards = 2;
            else if (QUESTRECORD_GetQuestState(pQuestFlags, 36, 7))
                nRewards = 1;
            for (long long i = 0; i < nRewards; ++i)
            {
                if (sub_000000014031E2A0(pQuestArg->pGame, pQuestArg->pPlayer, g_0000000141902AE0[i], 0, 2, 1))
                    bRewardGranted = true;
            }

            if (bRewardGranted)
            {
                QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nKind, 0);
                QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nKind, 1);
                sub_0000000140281390(pQuestFlags, pQuestData->nKind);
                QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer));
                D2GSPacketSrv5D tPacket = {};
                tPacket.nHeader = 0x5D;
                tPacket.nQuestId = 32;
                tPacket.nFlags = 2;
                CLIENTS_SendPacket5D(SUNIT_GetClientFromPlayer(pQuestArg->pPlayer), &tPacket);
            }
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
    }
}
