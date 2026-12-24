// Unpacks a message and forwards its fields, with the last three packed into a small record passed by address.
struct sub_0000000140100980_Extra
{
    int nValue;              // +0x00
    unsigned short wSecond;  // +0x04
    unsigned short wFirst;   // +0x06
};

struct sub_0000000140100980_Message
{
    unsigned char bType;     // +0x00
    unsigned char bMode;     // +0x01
    unsigned short wKind;    // +0x02
    int nTarget;             // +0x04
    int nUnit;               // +0x08
    unsigned short wFirst;   // +0x0C
    char unk0x0E[0x02];
    int nValue;              // +0x10
    unsigned short wSecond;  // +0x14
};

void sub_00000001401159B0(int nUnit, int nTarget, int nMode, unsigned short wKind, sub_0000000140100980_Extra* pExtra);   // 0x00000001401159B0

// 0x0000000140100980
void sub_0000000140100980(const sub_0000000140100980_Message* pMessage)
{
    sub_0000000140100980_Extra tExtra;
    tExtra.wFirst = pMessage->wFirst;
    tExtra.nValue = pMessage->nValue;
    tExtra.wSecond = pMessage->wSecond;
    sub_00000001401159B0(pMessage->nUnit, pMessage->nTarget, pMessage->bMode, pMessage->wKind, &tExtra);
}
