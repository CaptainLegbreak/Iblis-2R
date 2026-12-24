// argument 5 of SKILLS_AssignSkill (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void SKILLS_AssignSkill(Unit* pUnit, unsigned short nId, unsigned char nValue, int nUnused, int nDropped);   // 0x0000000140248F70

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
    Unit* pUnit = CLIENT_FindUnit(pPacket->nUnitId, 0);
    if (pUnit && nCount)
    {
        for (unsigned long long i = nCount; i; --i)
        {
            SKILLS_AssignSkill(pUnit, pEntry->nId, pEntry->nValue, 0, 0);
            ++pEntry;
        }
    }
}
