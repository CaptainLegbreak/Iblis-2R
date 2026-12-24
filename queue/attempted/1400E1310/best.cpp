// argument 5 of sub_0000000140248F70 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Unit;
Unit* sub_0000000140067470(int, int);   // 0x0000000140067470
void sub_0000000140248F70(Unit* pUnit, unsigned short nId, unsigned char nValue, int nUnused, int nDropped);   // 0x0000000140248F70

#pragma pack(push, 1)
struct Entry_1400E1310
{
    unsigned short nId;    // 0x00
    unsigned char nValue;  // 0x02
};
struct Packet_1400E1310
{
    unsigned char nCmd;              // 0x00
    unsigned char nCount;            // 0x01
    int nUnitId;                     // 0x02
    Entry_1400E1310 aEntries[1];     // 0x06
};
#pragma pack(pop)

// Looks up a unit and applies each entry of the packet to it.
// 0x00000001400E1310
void sub_00000001400E1310(Packet_1400E1310* pPacket)
{
    unsigned char nCount = pPacket->nCount;
    Entry_1400E1310* pEntry = pPacket->aEntries;
    Unit* pUnit = sub_0000000140067470(pPacket->nUnitId, 0);
    if (pUnit && nCount)
    {
        for (unsigned long long i = nCount; i; --i)
        {
            sub_0000000140248F70(pUnit, pEntry->nId, pEntry->nValue, 0, 0);
            ++pEntry;
        }
    }
}
