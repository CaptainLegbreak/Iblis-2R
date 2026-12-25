#include "D2Assert.h"
#include <cstring>
struct Target_140313930;
struct Message_1403112B0;
void sub_00000001402F4780(Target_140313930* pTarget, Message_1403112B0* pSource);   // 0x00000001402F4780
#pragma pack(push, 1)
struct Packet_1402F4790
{
    unsigned char nId;                      // 0x00
    unsigned char nKind;                    // 0x01
    unsigned char nLanguage;                // 0x02
    unsigned char n03;                      // 0x03
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
    unsigned char n09;                      // 0x09
    char szName[0x3D];                      // 0x0A
    char szText[0x100];                     // 0x47
};
#pragma pack(pop)
struct Client_1402F4790
{
    int unk000;
    int nState;                             // 0x004
    char pad008[0x628 - 0x08];
    Client_1402F4790* pNext;                 // 0x628
};
struct D2GameStrc
{
    char pad000[0x138];
    Client_1402F4790* pClientList;              // 0x138
};

// Sends a system text to every client that is in the game.
// 0x00000001402F4790
void sub_00000001402F4790(D2GameStrc* pGame, const char* szText)
{
    Packet_1402F4790 tPacket;
    tPacket.nId = 0x26;
    tPacket.nKind = 4;
    tPacket.n04 = 0;
    tPacket.n03 = 0;
    tPacket.n08 = 3;
    tPacket.n09 = 0;
    tPacket.szName[0] = 0;
    memcpy(tPacket.szText, szText, sizeof(tPacket.szText));
    tPacket.nLanguage = 0;
    D2_ASSERT(pGame);
    for (Client_1402F4790* pClient = pGame->pClientList; pClient; pClient = pClient->pNext)
    {
        if (pClient->nState == 4)
            sub_00000001402F4780(reinterpret_cast<Target_140313930*>(pClient), reinterpret_cast<Message_1403112B0*>(&tPacket));
    }
}
