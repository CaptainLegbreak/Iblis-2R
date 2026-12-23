struct D2ClientStrc
{
    int nClientId;                          // 0x00
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0xB2 - 0x18];
    unsigned short nSoundId;                // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                 // 0xB8
    char unk0xC0[0x124 - 0xC0];
    unsigned int dwFlagEx;                  // 0x124
};
struct Context_1404395B0
{
    char unk0x00[0x18];
    D2UnitStrc* pUnit;                      // 0x18
};
struct Source_1404395B0
{
    char unk0x00[0x1C];
    unsigned char nValue;                   // 0x1C
};
struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pData);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10

#pragma pack(push, 1)
struct D2GSPacketSrv5D
{
    unsigned char nHeader;                  // 0x00
    unsigned char nQuestId;                 // 0x01
    unsigned char nFlags;                   // 0x02
    unsigned char nNewState;                // 0x03
    unsigned short unk0x04;                 // 0x04
};
#pragma pack(pop)

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return nullptr;
    return pPlayer->pPlayerData->pClient;
}
inline void CLIENTS_SendPacket5D(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket)
{
    D2GSPacketSrv5D tPacket = *pPacket;
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket + 1) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
    }
}

// Sends the quest packet of quest 16, with the source's value and a state, to the player of the context.
// 0x00000001404395B0
void sub_00000001404395B0(Source_1404395B0* pSource, Context_1404395B0* pContext, unsigned char nArg)
{
    D2GSPacketSrv5D tPacket = {};
    tPacket.nHeader = 0x5D;
    tPacket.nQuestId = 0x10;
    tPacket.nFlags = pSource->nValue;
    tPacket.nNewState = nArg;
    CLIENTS_SendPacket5D(SUNIT_GetClientFromPlayer(pContext->pUnit), &tPacket);
}
