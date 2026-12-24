// argument 5 of sub_0000000140248F70 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// Unpacks a packed message, finds the unit it names and applies the change to it.
#pragma pack(push, 1)
struct sub_00000001400E1240_Message
{
    unsigned char bType;     // +0x00
    unsigned char bKind;     // +0x01
    unsigned char bMode;     // +0x02
    int nUnit;               // +0x03
    unsigned short wValue;   // +0x07
    unsigned char bFlag;     // +0x09
};
#pragma pack(pop)

void* sub_0000000140067470(int nUnit, unsigned char bKind);   // 0x0000000140067470
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000140248F70(void* pUnit, int nValue, unsigned char bFlag, unsigned char bMode, int nDropped);   // 0x0000000140248F70

// 0x00000001400E1240
void sub_00000001400E1240(const sub_00000001400E1240_Message* pMessage)
{
    int nValue = pMessage->wValue;
    void* pUnit = sub_0000000140067470(pMessage->nUnit, pMessage->bKind);
    if (pUnit)
        sub_0000000140248F70(pUnit, nValue, pMessage->bFlag, pMessage->bMode, 0);
}
