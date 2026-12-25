struct Inventory;
struct ItemLink { Inventory* inventory; };
struct ItemData { unsigned char reserved[160]; ItemLink link; };
struct Unit { int type; unsigned char reserved04[4]; unsigned int dwUnitId; int nModeC; ItemData* data; };
struct Inventory { unsigned int signature; unsigned char reserved[60]; Unit* cursor; };

#pragma pack(push, 1)
struct Packet_1400DE770
{
    unsigned char nHeader;   // 0x00
    unsigned char nUnitType;   // 0x01
    unsigned int dwUnitId;   // 0x02
};
#pragma pack(pop)

extern int g_PlayerIndex; // 0x0000000141DD2314
extern int g_0000000141DEBD7C;   // 0x0000000141DEBD7C
extern unsigned char g_0000000141DEBD6E;   // 0x0000000141DEBD6E
extern unsigned int g_0000000141DEBD73;   // 0x0000000141DEBD73
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
Unit* sub_000000014006B290(int); // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
struct D2UnitStrc;
int INVENTORY_RemoveItem(D2UnitStrc*); // 0x000000014023DD50
void sub_0000000140133D30(Unit*); // 0x0000000140133D30
// iblis: differs this unit's own types for the same values
void CUNIT_RemoveClientSideUnit(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067700
inline void RemoveUnit_140067700(int nUnitId, int nUnitType)
{
    CUNIT_RemoveClientSideUnit(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// iblis: differs this unit's own types for the same values
void sub_000000014014BC90();   // 0x000000014014BC90

// non-original: named inline cursor accessor keeps the two null-return guards explicit.
static __forceinline Unit* GetCursor_1400E2960(Inventory* pInventory) { if (!pInventory) return nullptr; if (pInventory->signature!=0x01020304) return nullptr; return pInventory->cursor; }

// For the local player's unit named in the packet: drops the item on its cursor (unlinking it first when it is an
// item with data), removes that unit and, when it was the one a pending refresh waits on, schedules the refresh.
// 0x00000001400E2960
void sub_00000001400E2960(const Packet_1400DE770* pPacket)
{
    Packet_1400DE770 tPacket = *pPacket;
    Unit* pUnit = GetUnit_140067470(tPacket.dwUnitId, tPacket.nUnitType);
    if (!pUnit || pUnit != sub_000000014006B290(g_PlayerIndex))
        return;
    struct { Inventory* v; } pInventory = { (Inventory*)sub_0000000140236970(pUnit) };
    if (!pInventory.v || pInventory.v->signature != 0x01020304)
        return;
    Unit* pItem = pInventory.v->cursor;
    if (!pItem)
        return;
    unsigned int dwItemId = pItem->dwUnitId;
    if (pItem->type == 4 && pItem->data)
    {
        ItemLink* pLink = &pItem->data->link;
        if (pLink)
            INVENTORY_RemoveItem((D2UnitStrc*)pItem);
    }
    sub_0000000140133D30(GetCursor_1400E2960(pInventory.v));
    RemoveUnit_140067700(dwItemId, pItem->type);
    if (g_0000000141DEBD7C && g_0000000141DEBD6E == 1 && dwItemId == g_0000000141DEBD73)
        sub_000000014014BC90();
}
