struct D2UnitStrc;

#pragma pack(push, 1)
struct sub_00000001401C76D0_Packet
{
    unsigned char nHeader;                           // +0x00
    unsigned char nUnitType;                         // +0x01
    unsigned char nValue;                            // +0x02
    int nUnitId;                                     // +0x03
};
#pragma pack(pop)

D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
void sub_00000001401C9610(D2UnitStrc* pItem);   // 0x00000001401C9610

// 0x00000001401C76D0
void sub_00000001401C76D0(sub_00000001401C76D0_Packet* pPacket)
{
    D2UnitStrc* pItem = sub_000000014009A5D0_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (pItem)
    {
        sub_00000001401C9610(pItem);
    }
}
