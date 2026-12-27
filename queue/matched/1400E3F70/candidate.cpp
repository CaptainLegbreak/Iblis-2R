#pragma pack(push, 1)
struct Packet_1400E3F70
{
    unsigned char nId;                      // 0x00
    int nUnitId;                            // 0x01
    unsigned short nX;                      // 0x05
    unsigned short nY;                      // 0x07
    unsigned short n09;                     // 0x09
    unsigned short n0B;                     // 0x0B
};
#pragma pack(pop)
void sub_00000001400D0F20(int nUnitId, int nX, int nY, int nUnread, int nValue);   // 0x00000001400D0F20

// 0x00000001400E3F70
void sub_00000001400E3F70(const Packet_1400E3F70* pPacket)
{
    sub_00000001400D0F20(pPacket->nUnitId, pPacket->nX, pPacket->nY, 0, pPacket->n0B);
}
