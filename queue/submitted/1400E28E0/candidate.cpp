// Sets or clears flag bits on an item's data, as a packed 13-byte request asks.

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

#pragma pack(push, 1)
struct Request_1400E28E0
{
    unsigned char nType;                    // 0x00
    int nUnitId;                            // 0x01
    unsigned int dwFlags;                   // 0x05
    int bSet;                               // 0x09
};
#pragma pack(pop)

struct ItemData_1400E28E0
{
    char aUnk00[0x18];
    unsigned int dwFlags;                   // 0x18
};

struct Unit_1400E28E0
{
    int nUnitType;                          // 0x00
    char aUnk04[0x10 - 0x04];
    ItemData_1400E28E0* pItemData;          // 0x10
};

// 0x00000001400E28E0
void sub_00000001400E28E0(const Request_1400E28E0* pRequest)
{
    Request_1400E28E0 tRequest = *pRequest;
    Unit_1400E28E0* pUnit = (Unit_1400E28E0*)CLIENT_FindUnit(tRequest.nUnitId, 4);
    if (!pUnit || pUnit->nUnitType != 4)
        return;
    ItemData_1400E28E0* pItemData = pUnit->pItemData;
    if (!pItemData)
        return;
    unsigned long long dwCurrent = pItemData->dwFlags;
    unsigned int dwFlags = tRequest.dwFlags;
    if (tRequest.bSet)
        pItemData->dwFlags = dwFlags | dwCurrent;
    else
        pItemData->dwFlags = ~dwFlags & dwCurrent;
}
