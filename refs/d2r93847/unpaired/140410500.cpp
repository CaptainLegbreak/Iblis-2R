// 0x0000000140410500  Source/D2Game/Player/PlrMsgCheats.cpp
// A cheat handler (D2R-only): reads its argument as an unsigned decimal item id (any other character refuses) and,
// when Items.txt has that row, sends the player a chat packet (0x26, type 2, from "I") reading "ITEM <id> = <debug
// name>" (the name from 0x140308DA0). Handler signature as the cheat table's other entries use it: (game, player,
// arguments).
struct D2UnitStrc;
struct D2ClientStrc;
struct D2ItemsTxt;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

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

D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
char* DATATBLS_GetUnitTypeAndClassDebugName(unsigned char nDataSet, int nUnitType, short nClassId, char* szBuffer, int nBufferSize);   // 0x0000000140308DA0
int sub_0000000140416830(char* szDest, const char* szFormat, ...);   // 0x0000000140416830
void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140477A30(D2ClientStrc* pClient, D2GSPacketSrv26* pPacket);   // 0x0000000140477A30

// 0x0000000140410500
int PLRMSGCHEATS_CheatAllskills(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    int bResult = 0;
    if (szArgs)
    {
        unsigned int nScale = 1;
        unsigned int nLength = 0;
        int nItemId = 0;
        for (const char* pChar = szArgs; *pChar; ++pChar)
        {
            nScale *= 10;
            ++nLength;
        }

        for (unsigned int i = 0; i < nLength; ++i)
        {
            const char nChar = *szArgs;
            if (static_cast<unsigned char>(nChar - '0') > 9)
            {
                return 0;
            }

            ++szArgs;
            nScale /= 10;
            nItemId += (nChar - '0') * nScale;
        }

        if (DATATBLS_GetItemsTxtRecord(pGame->nDataSet, nItemId))
        {
            D2GSPacketSrv26 tPacket;
            char szName[0x20];
            char szText[0x100];
            tPacket.nHeader = 0x26;
            tPacket.nMessageType = 2;
            tPacket.nLanguageCode = 0;
            tPacket.nUnitType = 2;
            tPacket.nUnitGUID = 0;
            tPacket.nMessageColor = 0;
            tPacket.szName[0] = 'I';
            tPacket.szName[1] = '\0';
            sub_0000000140416830(szText, "ITEM %i = %s", nItemId, DATATBLS_GetUnitTypeAndClassDebugName(pGame->nDataSet, 4, static_cast<short>(nItemId), szName, sizeof(szName)));
            sub_0000000141227A80(tPacket.szMessage, sizeof(tPacket.szMessage), szText, sizeof(tPacket.szMessage));
            sub_0000000140477A30(SUNIT_GetClientFromPlayer(pPlayer), &tPacket);
            bResult = 1;
        }
    }

    return bResult;
}
