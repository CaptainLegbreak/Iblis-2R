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
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_000000014006CD00(D2UnitStrc* pUnit, int a2);   // 0x000000014006CD00

// 0x00000001400E35B0
void sub_00000001400E35B0(const UnitPacket* pPacket)
{
    D2UnitStrc* pUnit = ((D2UnitStrc*)sub_0000000140067470(pPacket->dwUnitId, pPacket->nUnitType));
    if (pUnit)
    {
        sub_000000014006CD00(pUnit, 0);
    }
}
