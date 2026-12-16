struct StringRange_14035E3C0
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035E3C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035E3C0* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

#pragma pack(push, 1)
struct Packet_14035E3C0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nValue6;                  // 0x01
    unsigned char nValue3;                  // 0x02
    int nZero;                              // 0x03
    int nValue5;                            // 0x07
    int nValue4;                            // 0x0B
};
#pragma pack(pop)

// Sends packet 0x2A with the given values to the target's client.
// 0x000000014035E3C0
void sub_000000014035E3C0(Target_14035EB80* pTarget, void* pUnused, unsigned char nValue3, int nValue4, int nValue5, unsigned char nValue6)
{
    Packet_14035E3C0 tPacket;
    tPacket.nValue5 = nValue5;
    tPacket.nValue6 = nValue6;
    tPacket.nZero = 0;
    tPacket.nCommand = 0x2A;
    tPacket.nValue3 = nValue3;
    tPacket.nValue4 = nValue4;
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        StringRange_14035E3C0 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
        reinterpret_cast<IEventSink_14035E3C0*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
    }
}
