// Sends a copy of a packet of up to five 0x43-byte entries to the unit, only as far as its last used entry; a set
// value at +9 is sent with its top bit set.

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

struct Target_140313930
{
    int nId;                                // 0x000
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct Entry_140313310
{
    char aData[0x43];
};

struct Packet_140313310
{
    char aHeader[0x09];                     // 0x00
    unsigned int nValue;                    // 0x09
    char aUnknown0D[0x14 - 0x0D];
    unsigned char nEntries;                 // 0x14
    Entry_140313310 aEntries[5];            // 0x15
};
#pragma pack(pop)

// 0x0000000140313310
void sub_0000000140313310(Target_140313930* pTarget, const Packet_140313310* pSource)
{
    Packet_140313310 tPacket = *pSource;
    unsigned long long nSize = tPacket.nEntries * sizeof(Entry_140313310);
    if (tPacket.nValue != 0xFFFFFFFF)
        tPacket.nValue |= 0x80000000;
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket),
                                         reinterpret_cast<const char*>(tPacket.aEntries) + nSize };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
    }
}
