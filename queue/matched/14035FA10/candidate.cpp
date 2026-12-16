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

struct Session_14035FA10
{
    char pad0x00000[0x19050];
    int nOverride;                          // 0x19050
};

struct Target_14035EB80
{
    int nId;                                // 0x000
    char pad0x004[0x2DC];
    Session_14035FA10* pSession;            // 0x2E0
    char pad0x2E8[0x3D8];
    int nValue;                             // 0x6C0
    int nSentValue;                         // 0x6C4
    char pad0x6C8[0x2D4];
    int nLevel;                             // 0x99C
    char pad0x9A0[0x04];
    unsigned char nRank;                    // 0x9A4
};

#pragma pack(push, 1)
struct Packet_14035FA10
{
    unsigned char nCommand;                 // 0x00
    int nValue;                             // 0x01
};
#pragma pack(pop)

// Sends packet 0x2D with the target's value when it changed since the last send.
// 0x000000014035FA10
void sub_000000014035FA10(Target_14035EB80* pTarget)
{
    if (!pTarget)
        return;

    int nValue = pTarget->nValue;
    if (pTarget->nSentValue == nValue)
        return;

    int nOverride = pTarget->pSession ? pTarget->pSession->nOverride : 0;
    bool bSkip = pTarget->nLevel < 1 ? false : pTarget->nRank >= 1;
    if (!nOverride && bSkip)
        return;

    pTarget->nSentValue = nValue;

    Packet_14035FA10 packet;
    packet.nCommand = 0x2D;
    packet.nValue = nValue;
    StringRange_14035EB80 range = { reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet) + sizeof(packet) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &range);
}
