// Item.cpp: handles an item-flag packet: finds the client item (unit type 4) by the packet's id and sets or clears
// the packet's flag on it.

struct D2UnitStrc;

#pragma pack(push, 1)
struct sub_00000001401C79F0_Packet
{
    unsigned char nHeader;                           // +0x00
    int nItemId;                                     // +0x01
    unsigned int dwFlag;                             // +0x05
    int bSet;                                        // +0x09
};
#pragma pack(pop)

D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet);   // 0x000000014036D8F0

// 0x00000001401C79F0
void sub_00000001401C79F0(sub_00000001401C79F0_Packet* pPacket)
{
    D2UnitStrc* pItem = sub_000000014009A5D0_FindUnit(pPacket->nItemId, 4);
    if (pItem)
    {
        ITEMS_SetItemFlag(pItem, pPacket->dwFlag, pPacket->bSet);
    }
}
