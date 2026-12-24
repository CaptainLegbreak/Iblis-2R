// Builds a 14-byte message (id worked out at run time from a fixed seed, the value, a flag), encodes it into a
// local buffer and hands the buffer on.
#pragma pack(push, 1)
struct Message_140192DD0
{
    unsigned char nId;          // 0x00
    int nValue;                 // 0x01
    char aPad5[0x06];           // 0x05
    unsigned char bFlag;        // 0x0B
    char aPadC[0x02];           // 0x0C
};
#pragma pack(pop)

struct Buffer_140192DD0
{
    char aData[0x200];
};

void sub_0000000140191780(Message_140192DD0* pMessage, Buffer_140192DD0* pBuffer);   // 0x0000000140191780
void sub_00000001401479B0(Buffer_140192DD0* pBuffer);   // 0x00000001401479B0

// 0x0000000140192DD0
void sub_0000000140192DD0(int nValue)
{
    Buffer_140192DD0 tBuffer;
    Message_140192DD0 tMessage = {};
    volatile unsigned int nSeed = 0xFD140694;
    unsigned int nKey = nSeed;
    nKey = (nKey >> 2) | (nKey << 30);
    nKey ^= 0x86B56B01;
    tMessage.nValue = nValue;
    nKey -= 0x2FD406B4;
    tMessage.bFlag = 1;
    nKey = (nKey >> 4) | (nKey << 28);
    tMessage.nId = (unsigned char)(nKey - 0x13);
    sub_0000000140191780(&tMessage, &tBuffer);
    sub_00000001401479B0(&tBuffer);
}
