typedef unsigned char uint8_t;
struct D2BitBufferStrc;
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
    char unk0x04[0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2QuestInfoStrc
{
    char unk0x00[0x2C];
    uint8_t n2C;                    // 0x2C
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2QuestStatusPacketStrc
{
    uint8_t nHeader;                        // 0x00
    uint8_t nValue;                         // 0x01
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
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
struct Target_14035EB80;
struct PayloadRef;
void sub_000000014035E2F0(Target_14035EB80* target,void*,unsigned char type,unsigned id,PayloadRef* payload);   // 0x000000014035E2F0
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10
// iblis: differs the target it takes is the player's client, the same object Target_14035EB80 names in the sender

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// sub_000000014035EB80, inlined across files by LTCG.
inline void SendToClient(D2UnitStrc* pUnit, const char* pData, int nSize)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    D2ClientStrc* pClient = pUnit->pPlayerData->pClient;
    if (!pClient)
        return;
    sub_000000014035FA10(pClient);
    int nId = pClient->nClientId;
    StringRange_14035EB80 data = { pData, pData + nSize };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(nId, &data);
}

// Sends the player's quest flags to their client, then a two-byte 0x89 packet with the quest control's
// byte at +0x2C.
// 0x000000014036B560
int sub_000000014036B560(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2QuestStatusPacketStrc tPacket;
    tPacket.nHeader = 0x89;
    tPacket.nValue = pGame->pQuestControl->n2C;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    sub_000000014035E2F0((Target_14035EB80*)(GetClient(pPlayer)), 0, 6, 0, (PayloadRef*)pQuestFlags);
    SendToClient(pPlayer, (const char*)&tPacket, sizeof(tPacket));
    return 0;
}
