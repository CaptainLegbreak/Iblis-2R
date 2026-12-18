// SCmd.cpp: handles a server command carrying a value at +0x01: passes it to 0x1400924B0, then to 0x1400FDDB0 for
// the local player when there is one.

struct D2UnitStrc;

#pragma pack(push, 1)
struct sub_000000014012C890_Packet
{
    unsigned char nCmd;                              // +0x00
    int nValue;                                      // +0x01
};
#pragma pack(pop)

void sub_00000001400924B0(int nValue);   // 0x00000001400924B0
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_00000001400FDDB0(D2UnitStrc* pPlayer, int nValue);   // 0x00000001400FDDB0

// 0x000000014012C890
void sub_000000014012C890(sub_000000014012C890_Packet* pPacket)
{
    const int nValue = pPacket->nValue;
    sub_00000001400924B0(nValue);
    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    if (pPlayer)
    {
        sub_00000001400FDDB0(pPlayer, nValue);
    }
}
