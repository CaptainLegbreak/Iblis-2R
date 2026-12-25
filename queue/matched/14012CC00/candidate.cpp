#pragma pack(push, 1)
// Client packet 0x3D: a header byte and one word.
struct Packet3D_14012CC00
{
    unsigned char nHeader;
    unsigned short nValue;
};
#pragma pack(pop)
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

// Sends packet 0x3D with the value 30.
// 0x000000014012CC00
void sub_000000014012CC00()
{
    Packet3D_14012CC00 tPacket;
    tPacket.nHeader = 0x3D;
    tPacket.nValue = 30;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
