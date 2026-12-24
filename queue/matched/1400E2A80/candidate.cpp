// Runs the unit action of a packed request on the unit it names.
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
void ITEM_RefreshEquippedItems(Unit* pUnit);   // 0x00000001400A7280

#pragma pack(push, 1)
struct Request_1400E2A80
{
    unsigned char nType;                    // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned char n02;                      // 0x02
    int nUnitId;                            // 0x03
    unsigned short n07;                    // 0x07
};
#pragma pack(pop)

// 0x00000001400E2A80
void sub_00000001400E2A80(const Request_1400E2A80* pRequest)
{
    Request_1400E2A80 tRequest = *pRequest;
    Unit* pUnit = CLIENT_FindUnit(tRequest.nUnitId, tRequest.nUnitType);
    if (pUnit)
        ITEM_RefreshEquippedItems(pUnit);
}
