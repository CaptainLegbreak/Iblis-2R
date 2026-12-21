// Sends a copy of a packet of up to five 0x43-byte entries to the unit, only as far as its last used entry; a set
// value at +9 is sent with its top bit set.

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

struct Target_14035EB80
{
    int nId;                                // 0x000
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

#pragma pack(push, 1)
struct Entry_14035E560
{
    char aData[0x43];
};

struct Packet_14035E560
{
    char aHeader[0x09];                     // 0x00
    unsigned int nValue;                    // 0x09
    char aUnknown0D[0x14 - 0x0D];
    unsigned char nEntries;                 // 0x14
    Entry_14035E560 aEntries[5];            // 0x15
};
#pragma pack(pop)

// 0x000000014035E560
void sub_000000014035E560(Target_14035EB80* pTarget, const Packet_14035E560* pSource)
{
    Packet_14035E560 tPacket = *pSource;
    unsigned long long nSize = tPacket.nEntries * sizeof(Entry_14035E560);
    if (tPacket.nValue != 0xFFFFFFFF)
        tPacket.nValue |= 0x80000000;
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket),
                                         reinterpret_cast<const char*>(tPacket.aEntries) + nSize };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
    }
}
