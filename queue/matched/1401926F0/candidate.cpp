#include <intrin.h>

extern void* g_0000000141E14918;   // 0x0000000141E14918
// iblis: differs read here as a 32-bit id (dword compare and load in the image)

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

// Sends the trade message for the current trade, if there is one; the message id is kept scrambled and worked out
// at run time.
// 0x00000001401926F0
bool sub_00000001401926F0()
{
    if ((*(int*)&g_0000000141E14918))
    {
        Buffer_140192DD0 tBuffer;
        Message_140192DD0 tPacket = {};
        volatile unsigned int nScrambled = 0xC1EC0450;
        unsigned int nValue = nScrambled + 0x32C19DB9;
        tPacket.bFlag = 1;
        nValue = _rotr(nValue, 15);
        nValue += 0x4C94A4BA;
        nValue = _rotr(nValue, 2);
        nValue ^= 0xA9;
        tPacket.nId = (unsigned char)nValue;
        tPacket.nValue = (*(int*)&g_0000000141E14918);
        sub_0000000140191780(&tPacket, &tBuffer);
        sub_00000001401479B0(&tBuffer);
        return true;
    }
    return false;
}
