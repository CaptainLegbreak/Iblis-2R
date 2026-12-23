#include <intrin.h>

extern void* g_0000000141E14910;   // 0x0000000141E14910
// iblis: differs this function reads it as a 32-bit trade id (dword compare and load in the image)
extern void* g_0000000141E14918;   // 0x0000000141E14918
// iblis: differs read here only as a 32-bit flag (dword compare in the image)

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
// 0x0000000140192D10
bool sub_0000000140192D10()
{
    if (!(*(int*)&g_0000000141E14910) && !(*(int*)&g_0000000141E14918))
        return false;

    Buffer_140192DD0 tBuffer;
    Message_140192DD0 tPacket = {};
    volatile unsigned int nScrambled = 0xFDC29844;
    unsigned int nValue = nScrambled + 0x0FD39BE1;
    tPacket.bFlag = 1;
    nValue ^= 0x4636CC99;
    nValue = _rotr(nValue, 14);
    nValue += 0x1D0F297D;
    nValue = _rotr(nValue, 9);
    tPacket.nId = (unsigned char)nValue;
    tPacket.nValue = (*(int*)&g_0000000141E14910);
    sub_0000000140191780(&tPacket, &tBuffer);
    sub_00000001401479B0(&tBuffer);
    return true;
}
