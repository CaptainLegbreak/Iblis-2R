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
struct Object_140416E70
{
    char unk0x00[0x0C];
    int nState;                             // 0x0C
};
struct Context_140416E70
{
    char unk0x00[0x08];
    Object_140416E70* pObject;              // 0x08
    D2UnitStrc* pPlayer;                    // 0x10
};
struct Packet_140416E70
{
    unsigned char nHeader;                  // 0x00
    unsigned char nValue;                   // 0x01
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
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10
// iblis: differs the target it takes is the player's client, the same object Target_14035EB80 names in the sender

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

// 0x0000000140416E70
int sub_0000000140416E70(Context_140416E70* pContext)
{
    if (pContext->pObject && pContext->pObject->nState)
        return 0;
    D2UnitStrc* pPlayer = pContext->pPlayer;
    if (pPlayer && pPlayer->dwUnitType == 0)
    {
        Packet_140416E70 tPacket;
        tPacket.nHeader = 0x77;
        tPacket.nValue = 0x10;
        SendToClient(pPlayer, (const char*)&tPacket, sizeof(tPacket));
    }
    return 1;
}
