// argument 5 of sub_000000014028FEF0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Unit;
Unit* sub_000000014006DD30(int, int);   // 0x000000014006DD30
void sub_000000014028FEF0(Unit* pUnit, unsigned short nId, unsigned char nValue, int nUnused, int nDropped);   // 0x000000014028FEF0

#pragma pack(push, 1)
struct Entry_1400FD570
{
    unsigned short nId;    // 0x00
    unsigned char nValue;  // 0x02
};
struct Packet_1400FD570
{
    unsigned char nCmd;              // 0x00
    unsigned char nCount;            // 0x01
    int nUnitId;                     // 0x02
    Entry_1400FD570 aEntries[1];     // 0x06
};
#pragma pack(pop)

// Looks up a unit and applies each entry of the packet to it.
// 0x00000001400FD570
void sub_00000001400FD570(Packet_1400FD570* pPacket)
{
    unsigned char nCount = pPacket->nCount;
    Entry_1400FD570* pEntry = pPacket->aEntries;
    Unit* pUnit = sub_000000014006DD30(pPacket->nUnitId, 0);
    if (pUnit && nCount)
    {
        for (unsigned long long i = nCount; i; --i)
        {
            sub_000000014028FEF0(pUnit, pEntry->nId, pEntry->nValue, 0, 0);
            ++pEntry;
        }
    }
}
