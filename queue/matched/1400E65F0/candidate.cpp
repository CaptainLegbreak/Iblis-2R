struct Unit
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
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
#pragma pack(push, 1)
struct Packet_1400E65F0
{
    unsigned char nId;                      // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned short nState;                  // 0x02
    int nUnitId;                            // 0x04
};
#pragma pack(pop)
struct Record_140180910
{
    char pad000[0x1C];
    short nHandler;                         // 0x1C
    char pad01E[0x30 - 0x1E];
    short nOverlay;                         // 0x30
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
struct Entry_14020EC20;
struct Unit_14020EC20;
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
struct D2UnitStrc;
void sub_000000014011F860(D2UnitStrc* pUnit, void* pEntry, int nState);   // 0x000000014011F860
void PLRSKILLS_EndState(Unit* pUnit, int nState);   // 0x000000014018C720
typedef void StateHandler_1400E65F0(Unit* pUnit, int nState);
extern StateHandler_1400E65F0* const g_000000014156CF30[];   // 0x000000014156CF30

// Ends the state the message names on its unit: the state's own handler, its overlay, then the rest.
// 0x00000001400E65F0
void sub_00000001400E65F0(const Packet_1400E65F0* pPacket)
{
    Unit* pUnit = CLIENT_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;
    int nState = pPacket->nState;
    Record_140180910* pRecord = sub_0000000140180910(pUnit->nItemsTxtVersion, nState);
    if (pRecord)
    {
        if (static_cast<unsigned short>(pRecord->nHandler) <= 0x1D && g_000000014156CF30[pRecord->nHandler])
            g_000000014156CF30[pRecord->nHandler](pUnit, nState);
        if (pRecord->nOverlay >= 0)
        {
            Entry_14020EC20* pEntry = sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(pUnit), nState);
            if (pEntry)
                sub_000000014011F860(reinterpret_cast<D2UnitStrc*>(pUnit), pEntry, nState);
        }
    }
    PLRSKILLS_EndState(pUnit, nState);
}
