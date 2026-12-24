struct D2UnitStrc;

struct Unit;
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_000000014006B040(D2UnitStrc* pUnit);   // 0x000000014006B040

#pragma pack(push, 1)
struct Unk1400DE800Packet
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitId;                  // 0x02
};
#pragma pack(pop)

// 0x00000001400DE800
void sub_00000001400DE800(const Unk1400DE800Packet* pPacket)
{
    D2UnitStrc* pUnit = ((D2UnitStrc*)sub_0000000140067470(pPacket->dwUnitId, pPacket->nUnitType));
    if (pUnit)
        sub_000000014006B040(pUnit);
}
