// Packet handler: looks the unit up by type and id and hands it on.
struct D2UnitStrc;

#pragma pack(push, 1)
struct UnitPacket
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitId;                  // 0x02
};
#pragma pack(pop)

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_0000000140076A60(D2UnitStrc* pUnit, int a2);   // 0x0000000140076A60

// 0x00000001400FF7C0
void sub_00000001400FF7C0(const UnitPacket* pPacket)
{
    D2UnitStrc* pUnit = ((D2UnitStrc*)sub_000000014006DD30(pPacket->dwUnitId, pPacket->nUnitType));
    if (pUnit)
    {
        sub_0000000140076A60(pUnit, 0);
    }
}
