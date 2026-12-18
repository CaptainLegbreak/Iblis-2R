// Sends client packet 0x31 (8 bytes: header, a byte, a word and a dword) through the client's send routine,
// which D2RLoader redirected to D2RCore.

#pragma pack(push, 1)
struct sub_00000001400ECB10_Packet
{
    unsigned char nHeader;                           // +0x00
    unsigned char nByte;                             // +0x01
    unsigned short nWord;                            // +0x02
    int nDword;                                      // +0x04
};
#pragma pack(pop)

void sub_0000000143E2B73C_Unknown(sub_00000001400ECB10_Packet* pPacket, int nSize);

// 0x00000001400ECB10
void sub_00000001400ECB10(int nDword, unsigned char nByte, unsigned short nWord)
{
    sub_00000001400ECB10_Packet tPacket;
    tPacket.nHeader = 0x31;
    tPacket.nByte = nByte;
    tPacket.nWord = nWord;
    tPacket.nDword = nDword;
    sub_0000000143E2B73C_Unknown(&tPacket, 8);
}
