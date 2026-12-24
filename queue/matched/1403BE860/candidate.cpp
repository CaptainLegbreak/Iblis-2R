// Unless the context's first object has a nonzero field at +0xC, sends the player the two-byte packet 0x77 0x10 and returns 1.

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
struct Object_1403BE860
{
    char unk0x00[0x0C];
    int nState;                             // 0x0C
};
struct Context_1403BE860
{
    char unk0x00[0x08];
    Object_1403BE860* pObject;              // 0x08
    D2UnitStrc* pPlayer;                    // 0x10
};
struct Packet_1403BE860
{
    unsigned char nHeader;                  // 0x00
    unsigned char nValue;                   // 0x01
};
struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0
// iblis: differs the target it takes is the player's client, the same object Target_140313930 names in the sender

inline void SendToClient(D2UnitStrc* pUnit, const char* pData, int nSize)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    D2ClientStrc* pClient = pUnit->pPlayerData->pClient;
    if (!pClient)
        return;
    sub_00000001403147B0(pClient);
    int nId = pClient->nClientId;
    StringRange_140313930 data = { pData, pData + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(nId, &data);
}

// 0x00000001403BE860
int sub_00000001403BE860(Context_1403BE860* pContext)
{
    if (pContext->pObject && pContext->pObject->nState)
        return 0;
    D2UnitStrc* pPlayer = pContext->pPlayer;
    if (pPlayer && pPlayer->dwUnitType == 0)
    {
        Packet_1403BE860 tPacket;
        tPacket.nHeader = 0x77;
        tPacket.nValue = 0x10;
        SendToClient(pPlayer, (const char*)&tPacket, sizeof(tPacket));
    }
    return 1;
}
