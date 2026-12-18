// 0x0000000140512E20
// D2R-only (debug): broadcasts the object-group placement statistics of a level build to every client as chat
// messages (0x26): how many times each of groups 1-96 was placed, the rooms where no group beat the odds, and the
// rooms that tried to place groups and the rooms without objects. Messages go through the game's client walk
// (0x1404040C0) with a callback that sends the packet (0x140477A30).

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

struct D2ObjectGroupStatsStrc
{
    char _unk0x00000[0x2068];
    unsigned short wPlacements[0x61];                  // +0x2068, by group (1-96)
    unsigned short wRoomsTried;                        // +0x212A
    unsigned short wRoomsNoGroup;                      // +0x212C
    char _unk0x0212E[0x80068 - 0x212E];
    unsigned short wRoomsNoObjects;                    // +0x80068
};

struct D2GameStrc
{
    char _unk0x0000[0x21D0];
    D2ObjectGroupStatsStrc* pGroupStats;               // +0x21D0
};

int sub_00000001400BF7B0(char* szBuffer, const char* szFormat, ...);   // 0x00000001400BF7B0
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
void sub_0000000140477A30(D2ClientStrc* pClient, D2GSPacketSrv26* pPacket);   // 0x0000000140477A30
int sub_00000001404040C0(D2GameStrc* pGame, void (*pfCallback)(D2ClientStrc* pClient, void* pArg), void* pArg, void* pFilter);   // 0x00000001404040C0
// iblis: differs the callback here returns nothing (it tail-calls the void packet send) and the game is typed

__forceinline void DRLGOBJ_BroadcastText(D2GameStrc* pGame, const char* szText)
{
    D2GSPacketSrv26 tPacket;
    tPacket.nNameColor = 0;
    tPacket.szName[0] = '\0';
    sub_0000000141227840(tPacket.szMessage, sizeof(tPacket.szMessage), szText);
    tPacket.nMessageColor = 0;
    tPacket.nHeader = 0x26;
    tPacket.nMessageType = 1;
    tPacket.nUnitGUID = 0;
    tPacket.nUnitType = 2;
    D2GSPacketSrv26* pPacket = &tPacket;
    sub_00000001404040C0(pGame, [](D2ClientStrc* pClient, void* pArg) { sub_0000000140477A30(pClient, *static_cast<D2GSPacketSrv26**>(pArg)); }, &pPacket, nullptr);
}

// 0x0000000140512E20
void sub_0000000140512E20(D2GameStrc* pGame)
{
    char szText[0x80];
    D2ObjectGroupStatsStrc* pStats = pGame->pGroupStats;
    for (int i = 1; i < 0x61; ++i)
    {
        if (pStats->wPlacements[i])
        {
            sub_00000001400BF7B0(szText, "Attempted to place group %d %d times\n", i, pStats->wPlacements[i]);
            DRLGOBJ_BroadcastText(pGame, szText);
        }
    }

    sub_00000001400BF7B0(szText, "%d Rooms where we wanted to place - no group beat the odds\n", pStats->wRoomsNoGroup);
    DRLGOBJ_BroadcastText(pGame, szText);
    sub_00000001400BF7B0(szText, "%d rooms tried to place 1+ group(s); %d rooms w/no objs\n", pStats->wRoomsTried, pStats->wRoomsNoObjects);
    DRLGOBJ_BroadcastText(pGame, szText);
}
