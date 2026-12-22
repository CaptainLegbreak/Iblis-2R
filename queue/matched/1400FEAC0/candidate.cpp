struct Inventory;
struct ItemLink { Inventory* inventory; };
struct ItemData { unsigned char reserved[160]; ItemLink link; };
struct Unit { int type; unsigned char reserved04[4]; unsigned int dwUnitId; int nModeC; ItemData* data; };
struct Inventory { unsigned int signature; unsigned char reserved[60]; Unit* cursor; };

#pragma pack(push, 1)
struct Packet_1400FA930
{
    unsigned char nHeader;   // 0x00
    unsigned char nUnitType;   // 0x01
    unsigned int dwUnitId;   // 0x02
};
#pragma pack(pop)

extern int g_PlayerIndex; // 0x0000000141EBE5EC
extern int g_0000000141EDAFEC;   // 0x0000000141EDAFEC
extern unsigned char g_0000000141EDAFDE;   // 0x0000000141EDAFDE
extern unsigned int g_0000000141EDAFE3;   // 0x0000000141EDAFE3
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
void sub_0000000140284D40(Unit*); // 0x0000000140284D40
void sub_000000014015F290(Unit*); // 0x000000014015F290
// iblis: differs this unit's own types for the same values
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs this unit's own types for the same values
void sub_000000014017DE20();   // 0x000000014017DE20

// non-original: named inline cursor accessor keeps the two null-return guards explicit.
static __forceinline Unit* GetCursor_1400FEAC0(Inventory* pInventory) { if (!pInventory) return nullptr; if (pInventory->signature!=0x01020304) return nullptr; return pInventory->cursor; }

// For the local player's unit named in the packet: drops the item on its cursor (unlinking it first when it is an
// item with data), removes that unit and, when it was the one a pending refresh waits on, schedules the refresh.
// 0x00000001400FEAC0
void sub_00000001400FEAC0(const Packet_1400FA930* pPacket)
{
    Packet_1400FA930 tPacket = *pPacket;
    Unit* pUnit = sub_000000014006DD30(tPacket.dwUnitId, tPacket.nUnitType);
    if (!pUnit || pUnit != sub_0000000140073B10(g_PlayerIndex))
        return;
    struct { Inventory* v; } pInventory = { (Inventory*)sub_000000014027D6D0(pUnit) };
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
            sub_0000000140284D40(pItem);
    }
    sub_000000014015F290(GetCursor_1400FEAC0(pInventory.v));
    sub_000000014006EE70(dwItemId, pItem->type);
    if (g_0000000141EDAFEC && g_0000000141EDAFDE == 1 && dwItemId == g_0000000141EDAFE3)
        sub_000000014017DE20();
}
