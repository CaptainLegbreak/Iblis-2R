// iblis: std:c++17
// 0x00000001404817F0  Source/D2Game/Game/SCmd.cpp
// Adapted from Iblis-Codex D2GAME_PACKETS_SendPacket (1.14d, Source/D2Game/GAME/SCmd.cpp) and D2MOO (MIT): hands a
// packet to the network layer for a client. D2R first tells the client which stream position follows (packet 0x2D)
// when the acknowledged and the sent positions differ and the saved stream cannot be replayed.
#include "D2Assert.h"

struct D2GameStrc;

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
