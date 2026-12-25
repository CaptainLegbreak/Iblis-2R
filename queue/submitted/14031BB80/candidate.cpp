// QUESTS_StateDebug (Quests.cpp). D2R sends the debug text itself, as a chat packet to every client that is in the
// game, where 1.14d formatted the state and called PLRMSG_BroadcastChatMessage (Iblis-Codex 0x00544350, credit Codex).
#include "D2Assert.h"

extern "C" unsigned long long __cdecl strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(strlen, memcpy, memset)

extern int g_0000000141C81490;   // 0x0000000141C81490

#pragma pack(push, 1)
struct ChatPacket_14031BB80
{
    unsigned char nHeader;                  // 0x00
    unsigned char nType;                    // 0x01
    unsigned char nLanguage;                // 0x02
    unsigned char nUnitType;                // 0x03
    unsigned int dwUnitId;                  // 0x04
    unsigned char nColor;                   // 0x08
    unsigned char nSubType;                 // 0x09
    unsigned char nFlags;                   // 0x0A
    char szName[0x3C];                      // 0x0B
    char szMessage[0x100];                  // 0x47
};
#pragma pack(pop)

struct Client_14031BB80
{
    char _unk0x000[0x4];
    int nState;                             // 0x004
    char _unk0x008[0x620];
    Client_14031BB80* pNext;                // 0x628
};

struct Game_14031BB80
{
    char _unk0x000[0x138];
    Client_14031BB80* pClientList;          // 0x138
};

struct Target_140313930;
struct Message_1403112B0;
void sub_00000001402F4780(Target_140313930* pTarget, Message_1403112B0* pSource);   // 0x00000001402F4780

// 0x000000014031BB80
void sub_000000014031BB80(Game_14031BB80* pGame, const char* szMessage)
{
    if (!g_0000000141C81490)
        return;

    unsigned long long nLength = strlen(szMessage);
    ChatPacket_14031BB80 tPacket;
    memset(tPacket.szName, 0, sizeof(tPacket.szName) + sizeof(tPacket.szMessage));
    tPacket.nHeader = 0x26;
    tPacket.nType = 1;
    tPacket.nLanguage = 0;
    tPacket.nUnitType = 2;
    tPacket.dwUnitId = 0;
    tPacket.nColor = 4;
    tPacket.nSubType = 0;
    tPacket.nFlags = 0;
    if (nLength > 0x100)
        nLength = 0x100;
    memcpy(tPacket.szMessage, szMessage, nLength);

    D2_ASSERT(pGame);
    for (Client_14031BB80* pClient = pGame->pClientList; pClient; pClient = pClient->pNext)
    {
        if (pClient->nState == 4)
            sub_00000001402F4780((Target_140313930*)pClient, (Message_1403112B0*)&tPacket);
    }
}
