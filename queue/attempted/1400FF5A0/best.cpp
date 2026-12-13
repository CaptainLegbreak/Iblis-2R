#pragma pack(push, 1)
struct Packet_00000001400FF5A0
{
    char unk0x00[0x03];
    unsigned long long nId;                 // 0x03
    int nIndex;                             // 0x0B
    unsigned char nFlags;                   // 0x0F
    char aBuffer[0x3D];                     // 0x10
    unsigned short nValue1;                 // 0x4D
    unsigned short nValue2;                 // 0x4F
    unsigned short nValue3;                 // 0x51
    unsigned short nValue4;                 // 0x53
    unsigned short nValue5;                 // 0x55
    unsigned long long nValue6;             // 0x57
    char szNames[1];                        // 0x5F
};
#pragma pack(pop)

unsigned long long strlen(const char* szString);

void sub_00000001400E80A0(unsigned long long nId, int nIndex, unsigned char nFlags, char* pBuffer, unsigned short nValue1, unsigned short nValue2, unsigned short nValue3, int nValue4, unsigned short nValue5, const char* szName1, const char* szName2, unsigned long long nValue6);   // 0x00000001400E80A0

// 0x00000001400FF5A0
void sub_00000001400FF5A0(Packet_00000001400FF5A0* pPacket)
{
    const char* szName1 = pPacket->szNames;
    const char* szName2 = szName1 + strlen(szName1) + 1;
    sub_00000001400E80A0(pPacket->nId, pPacket->nIndex, pPacket->nFlags, pPacket->aBuffer, pPacket->nValue1, pPacket->nValue2, pPacket->nValue3, pPacket->nValue4, pPacket->nValue5, szName1, szName2, pPacket->nValue6);
}
