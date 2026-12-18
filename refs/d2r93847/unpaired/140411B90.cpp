// 0x0000000140411B90  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): sends the player a chat packet (0x26, type 2, from "I") whose text is a local buffer
// the shipped build never fills (its formatting was compiled out). Handler signature as the cheat table's other
// entries use it: (game, player, arguments).
struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;

struct D2GSPacketSrv26
{
    unsigned char nHeader;                             // +0x00
    unsigned char nMessageType;                        // +0x01
    unsigned char nLanguageCode;                       // +0x02
    unsigned char nUnitType;                           // +0x03
    int nUnitGUID;                                     // +0x04
    unsigned char nMessageColor;                       // +0x08
    unsigned char nNameColor;                          // +0x09
    char szName[0x3D];                                 // +0x0A
    char szMessage[0x100];                             // +0x47
};

void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140477A30(D2ClientStrc* pClient, D2GSPacketSrv26* pPacket);   // 0x0000000140477A30

// 0x0000000140411B90
int sub_0000000140411B90(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    D2GSPacketSrv26 tPacket;
    char szMessage[0x100];
    tPacket.nHeader = 0x26;
    tPacket.nMessageType = 2;
    tPacket.nLanguageCode = 0;
    tPacket.nUnitType = 2;
    tPacket.nUnitGUID = 0;
    tPacket.nMessageColor = 0;
    tPacket.szName[0] = 'I';
    tPacket.szName[1] = '\0';
    sub_0000000141227A80(tPacket.szMessage, sizeof(tPacket.szMessage), szMessage, sizeof(tPacket.szMessage));
    sub_0000000140477A30(SUNIT_GetClientFromPlayer(pPlayer), &tPacket);
    return 1;
}
