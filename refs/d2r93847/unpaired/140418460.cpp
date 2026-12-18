// 0x0000000140418460  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): whether the cheat may use a cube recipe for the player. Tells the player why not (through
// 0x140418EC0's chat message) when the recipe is disabled, needs a higher difficulty than the game's, belongs to
// another class, or is an expansion recipe in a game whose data set is classic (1). Returns 1 when it may.
struct D2UnitStrc;
struct D2ClientStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2CubeMainTxt
{
    unsigned char bEnabled;                          // +0x00
    unsigned char nDifficulty;                       // +0x01
    unsigned char nClass;                            // +0x02
    char _unk0x03[0xB];
    unsigned short wOp;                              // +0x0E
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

void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140477A30(D2ClientStrc* pClient, D2GSPacketSrv26* pPacket);   // 0x0000000140477A30
int sub_0000000140416830(char* szBuffer, const char* szFormat, ...);   // 0x0000000140416830
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860

// 0x0000000140418EC0
void sub_0000000140418EC0(D2UnitStrc* pPlayer, const char* szMessage)
{
    D2GSPacketSrv26 tPacket;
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
}

// 0x0000000140418460
int sub_0000000140418460(D2GameStrc* pGame, D2UnitStrc* pPlayer, const D2CubeMainTxt* pCubeMainTxtRecord, int nRecipe)
{
    char szMessage[256];
    if (!pCubeMainTxtRecord->bEnabled)
    {
        sub_0000000140416830(szMessage, "Recipe #%d not enabled.", nRecipe);
        sub_0000000140418EC0(pPlayer, szMessage);
        return 0;
    }

    if (pCubeMainTxtRecord->nDifficulty > pGame->nDifficulty)
    {
        char szDifficulty[256];
        if (pCubeMainTxtRecord->nDifficulty == 1)
        {
            sub_0000000140416830(szDifficulty, "nightmare");
        }
        if (pCubeMainTxtRecord->nDifficulty == 2)
        {
            sub_0000000140416830(szDifficulty, "hell");
        }
        sub_0000000140416830(szMessage, "Recipe #%d requires at least %s difficulty.", nRecipe, szDifficulty);
        sub_0000000140418EC0(pPlayer, szMessage);
        return 0;
    }

#line 2543 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    if (pCubeMainTxtRecord->nClass != 0xFF && pCubeMainTxtRecord->nClass != UNITS_GetUnitClassId(pPlayer, __FILE__, __LINE__))
    {
        char szClass[256];
        switch (pCubeMainTxtRecord->nClass)
        {
        case 6:
            sub_0000000140416830(szClass, "assassin");
            break;
        case 4:
            sub_0000000140416830(szClass, "barbarian");
            break;
        case 3:
            sub_0000000140416830(szClass, "paladin");
            break;
        case 1:
            sub_0000000140416830(szClass, "sorceress");
            break;
        case 5:
            sub_0000000140416830(szClass, "druid");
            break;
        case 0:
            sub_0000000140416830(szClass, "amazon");
            break;
        case 2:
            sub_0000000140416830(szClass, "necromancer");
            break;
        case 7:
            sub_0000000140416830(szClass, "warlock");
            break;
        }
        sub_0000000140416830(szMessage, "Recipe #%d is class specific to %s.", nRecipe, szClass);
        sub_0000000140418EC0(pPlayer, szMessage);
        return 0;
    }

    if (pGame->nDataSet == 1 && pCubeMainTxtRecord->wOp >= 100)
    {
        sub_0000000140416830(szMessage, "Recipe #%d is expansion only.", nRecipe);
        sub_0000000140418EC0(pPlayer, szMessage);
        return 0;
    }

    return 1;
}
