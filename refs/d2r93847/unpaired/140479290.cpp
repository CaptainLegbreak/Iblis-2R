// iblis: std:c++17
// 0x0000000140479290  Source/D2Game/Game/SCmd.cpp
// Adapted from Iblis-Codex D2GAME_PACKETS_SendPacket0x01 (1.14d, Source/D2Game/GAME/SCmd.cpp): the game-info packet
// (difficulty, arena flags, expansion, ladder). D2R reads the arena flags straight from the game (+0x5658) with
// bit 17 cleared and bit 2 set. The send is D2GAME_PACKETS_SendPacket inlined.
#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x1];
    int nField108;                                  // +0x108
    char _unk0x10C[0x554C];
    unsigned int dwArenaFlags;                       // +0x5658
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2ClientStrc
{
    int dwClientId;                                  // +0x00
    char _unk0x04[0x2AC];
    D2GameStrc* pGame;                               // +0x2B0
};

struct D2PacketSpanStrc
{
    const unsigned char* pBegin;                     // +0x00
    const unsigned char* pEnd;                       // +0x08
};

struct sub_0000000140649610_Block;

struct sub_0000000140649610_Block
{
    virtual void V00();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void Send(int dwClientId, const D2PacketSpanStrc& tSpan);   // +0x28
};

#pragma pack(push, 1)
struct D2GSPacketSrv2D
{
    unsigned char nHeader;                           // +0x00
    int nStreamPosition;                             // +0x01
};
struct D2GSPacketSrv01
{
    unsigned char nHeader;                           // +0x00
    unsigned char nDifficulty;                       // +0x01
    unsigned int dwArenaFlags;                       // +0x02
    unsigned char nExpansion;                        // +0x06
    unsigned char nLadder;                           // +0x07
};
#pragma pack(pop)

int sub_0000000140484F30(D2ClientStrc* pClient);   // 0x0000000140484F30
int sub_0000000140484F40(D2ClientStrc* pClient);   // 0x0000000140484F40
bool sub_0000000140406270(D2GameStrc* pGame);   // 0x0000000140406270
bool sub_0000000140485820(D2ClientStrc* pClient, const unsigned char** ppData, int* pSize);   // 0x0000000140485820
void sub_0000000140486400(D2ClientStrc* pClient, int nValue);   // 0x0000000140486400
sub_0000000140649610_Block* sub_0000000140649610();   // 0x0000000140649610

// 0x00000001404817F0
void D2GAME_PACKETS_SendPacket(D2ClientStrc* pClient, const void* pPacket, size_t nPacketSize)
{
    if (!(pClient != nullptr))
    {
        if ([](...) -> bool
        {
#line 167 "D2Game\\src\\Game\\SCmd.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptClient != nullptr" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return;
    }

    if (sub_0000000140484F30(pClient) != sub_0000000140484F40(pClient))
    {
        const bool bFlag = sub_0000000140406270(pClient->pGame);
        const unsigned char* pSaved;
        int nSavedSize;
        const bool bSaved = sub_0000000140485820(pClient, &pSaved, &nSavedSize);
        if (bFlag || !bSaved)
        {
            sub_0000000140486400(pClient, sub_0000000140484F40(pClient));
            D2GSPacketSrv2D tPacket;
            tPacket.nHeader = 0x2D;
            tPacket.nStreamPosition = sub_0000000140484F40(pClient);
            sub_0000000140649610()->Send(pClient->dwClientId, D2PacketSpanStrc{ reinterpret_cast<const unsigned char*>(&tPacket), reinterpret_cast<const unsigned char*>(&tPacket + 1) });
        }
    }

    sub_0000000140649610()->Send(pClient->dwClientId, D2PacketSpanStrc{ static_cast<const unsigned char*>(pPacket), static_cast<const unsigned char*>(pPacket) + nPacketSize });
}

// 0x0000000140479290
void D2GAME_PACKETS_SendPacket0x01(D2ClientStrc* pClient, unsigned char nHeader, D2GameStrc* pGame)
{
    D2GSPacketSrv01 packet01;

    packet01.nHeader = nHeader;
    packet01.dwArenaFlags = (pGame->dwArenaFlags & ~0x20000u) | 4;
    packet01.nDifficulty = pGame->nDifficulty;
    packet01.nExpansion = pGame->nDataSet <= 3 ? pGame->nDataSet : 0;
    packet01.nLadder = pGame->nField108 != 0;

    D2GAME_PACKETS_SendPacket(pClient, &packet01, sizeof(packet01));
}
