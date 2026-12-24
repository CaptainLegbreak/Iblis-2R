extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Packet_140120530
{
    unsigned char nType;                // 0x00
    unsigned char nLength;              // 0x01
    unsigned char bFirst;               // 0x02
    unsigned char aData[0xFF];          // 0x03
};

void sub_0000000140120240(const unsigned char* pData, unsigned long long nSize);   // 0x0000000140120240

// Sends a block of data as 'l' packets of up to 255 bytes; the first packet is flagged.
// 0x0000000140120530
void sub_0000000140120530(const unsigned char* pData, unsigned long long nSize)
{
    Packet_140120530 tPacket;
    tPacket.nType = 'l';
    tPacket.bFirst = 1;
    memset(tPacket.aData, 0, sizeof(tPacket.aData));
    while (nSize)
    {
        tPacket.nLength = static_cast<unsigned char>(nSize < 0xFF ? nSize : 0xFF);
        memcpy(tPacket.aData, pData, tPacket.nLength);
        sub_0000000140120240(reinterpret_cast<const unsigned char*>(&tPacket), tPacket.nLength + 3ull);
        pData += tPacket.nLength;
        tPacket.bFirst = 0;
        nSize -= tPacket.nLength;
    }
}
