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

struct Session_1403147B0
{
    char pad0x00000[0x17740];
    int nOverride;                          // 0x17740
};

struct Target_140313930
{
    int nId;                                // 0x000
    char pad0x004[0x2AC];
    Session_1403147B0* pSession;            // 0x2B0
    char pad0x2E8[0x3D8];
    int nValue;                             // 0x690
    int nSentValue;                         // 0x694
    char pad0x6C8[0x2D4];
    int nLevel;                             // 0x96C
    char pad0x9A0[0x04];
    unsigned char nRank;                    // 0x974
};

#pragma pack(push, 1)
struct Packet_1403147B0
{
    unsigned char nCommand;                 // 0x00
    int nValue;                             // 0x01
};
#pragma pack(pop)

// Sends packet 0x2D with the target's value when it changed since the last send.
// 0x00000001403147B0
void sub_00000001403147B0(Target_140313930* pTarget)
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

    Packet_1403147B0 packet;
    packet.nCommand = 0x2D;
    packet.nValue = nValue;
    StringRange_140313930 range = { reinterpret_cast<const char*>(&packet), reinterpret_cast<const char*>(&packet) + sizeof(packet) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &range);
}
