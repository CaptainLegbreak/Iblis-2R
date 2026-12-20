// Builds and sends packet 0x5E (0x21 bytes): three ints and two bytes from the arguments, then three triples of an
// int and two bytes from three parallel arrays.
#pragma pack(push, 1)
struct Packet5E_14014AC20
{
    unsigned char nId;                  // 0x00
    int nValue1;                        // 0x01
    int nValue2;                        // 0x05
    int nValue3;                        // 0x09
    unsigned char nByte1;               // 0x0D
    unsigned char nByte2;               // 0x0E
    struct
    {
        int nValue;
        unsigned char nFirst;
        unsigned char nSecond;
    } aEntries[3];                      // 0x0F
};
#pragma pack(pop)

void sub_0000000140146840(void* pPacket, int nSize);   // 0x0000000140146840

// 0x000000014014AC20
void sub_000000014014AC20(void* pUnused, int nValue1, unsigned char nByte2, int nValue2, int nValue3,
                          unsigned char nByte1, const int* pValues, const int* pFirst, const int* pSecond)
{
    Packet5E_14014AC20 tPacket;
    tPacket.nId = 0x5E;
    tPacket.nValue1 = nValue1;
    tPacket.nValue2 = nValue2;
    tPacket.nValue3 = nValue3;
    tPacket.nByte1 = nByte1;
    tPacket.nByte2 = nByte2;
    for (int i = 0; i < 3; ++i)
    {
        tPacket.aEntries[i].nValue = pValues[i];
        tPacket.aEntries[i].nFirst = (unsigned char)pFirst[i];
        tPacket.aEntries[i].nSecond = (unsigned char)pSecond[i];
    }
    sub_0000000140146840(&tPacket, sizeof(tPacket));
}
