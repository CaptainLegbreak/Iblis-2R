#pragma pack(push, 1)
// Client packet 0x3D: a header byte and one word.
struct Packet3D_14012CC60
{
    unsigned char nHeader;
    unsigned short nValue;
};
#pragma pack(pop)
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

// Sends packet 0x3D with the value 32.
// 0x000000014012CC60
void sub_000000014012CC60()
{
    Packet3D_14012CC60 tPacket;
    tPacket.nHeader = 0x3D;
    tPacket.nValue = 32;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
