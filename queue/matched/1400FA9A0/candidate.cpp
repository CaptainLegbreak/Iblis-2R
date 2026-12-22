struct D2UnitStrc;

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_0000000140073890(D2UnitStrc* pUnit);   // 0x0000000140073890

#pragma pack(push, 1)
struct Unk1400FA9A0Packet
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitId;                  // 0x02
};
#pragma pack(pop)

// 0x00000001400FA9A0
void sub_00000001400FA9A0(const Unk1400FA9A0Packet* pPacket)
{
    D2UnitStrc* pUnit = ((D2UnitStrc*)sub_000000014006DD30(pPacket->dwUnitId, pPacket->nUnitType));
    if (pUnit)
        sub_0000000140073890(pUnit);
}
