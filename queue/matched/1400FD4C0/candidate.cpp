// argument 5 of sub_000000014028FEF0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// Unpacks a packed message, finds the unit it names and applies the change to it.
#pragma pack(push, 1)
struct sub_00000001400FD4C0_Message
{
    unsigned char bType;     // +0x00
    unsigned char bKind;     // +0x01
    unsigned char bMode;     // +0x02
    int nUnit;               // +0x03
    unsigned short wValue;   // +0x07
    unsigned char bFlag;     // +0x09
};
#pragma pack(pop)

void* sub_000000014006DD30(int nUnit, unsigned char bKind);   // 0x000000014006DD30
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_000000014028FEF0(void* pUnit, int nValue, unsigned char bFlag, unsigned char bMode, int nDropped);   // 0x000000014028FEF0

// 0x00000001400FD4C0
void sub_00000001400FD4C0(const sub_00000001400FD4C0_Message* pMessage)
{
    int nValue = pMessage->wValue;
    void* pUnit = sub_000000014006DD30(pMessage->nUnit, pMessage->bKind);
    if (pUnit)
        sub_000000014028FEF0(pUnit, nValue, pMessage->bFlag, pMessage->bMode, 0);
}
