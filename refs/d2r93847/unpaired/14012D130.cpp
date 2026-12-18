#pragma pack(push, 1)
struct sub_000000014012D130_Packet
{
    unsigned char nHeader;                           // +0x00
    int nValue;                                      // +0x01
};
#pragma pack(pop)

struct D2UnitStrc;

int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_000000014034EC80(D2UnitStrc* pUnit, int nValue);   // 0x000000014034EC80

// 0x000000014012D130
void sub_000000014012D130(sub_000000014012D130_Packet* pPacket)
{
    int nValue = pPacket->nValue;
    D2UnitStrc* pUnit = sub_000000014009A480(sub_000000014008B2D0());
    sub_000000014034EC80(pUnit, nValue);
}
