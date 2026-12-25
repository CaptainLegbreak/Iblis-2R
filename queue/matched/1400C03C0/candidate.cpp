struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t);
};
struct Button_1400C03C0
{
    int nButton;                            // 0x00
    int nFirstKey;                          // 0x04
    int nSecondKey;                         // 0x08
};
struct Registry_1400BD800
{
    char pad0000[0x12EC];
    Button_1400C03C0 aButtons[6];            // 0x12EC
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
extern const char g_0000000141568C30[];   // 0x0000000141568C30
String_1400357E0 sub_00000001400C0220(int nSymbol, bool bSecond);   // 0x00000001400C0220

inline const Button_1400C03C0* FindButton_1400C03C0(int nKey)
{
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    for (const Button_1400C03C0& t : pRegistry->aButtons)
    {
        if (t.nFirstKey == nKey || t.nSecondKey == nKey)
            return &t;
    }
    return nullptr;
}

// The picture of the controller button that a key stands for; empty for the others.
// 0x00000001400C03C0
String_1400357E0 sub_00000001400C03C0(int nKey)
{
    const Button_1400C03C0* pButton = FindButton_1400C03C0(nKey);
    if (pButton)
    {
        const int nSecond = pButton->nSecondKey;
        switch (pButton->nButton)
        {
        case 0x1000:
            return sub_00000001400C0220(0xE00F, nSecond == nKey);
        case 0x800:
            return sub_00000001400C0220(0xE00E, nSecond == nKey);
        case 0x200:
            return sub_00000001400C0220(0xE00C, nSecond == nKey);
        case 0x2000:
            return sub_00000001400C0220(0xE010, nSecond == nKey);
        case 0x8000:
            return sub_00000001400C0220(0xE012, nSecond == nKey);
        case 0x4000:
            return sub_00000001400C0220(0xE011, nSecond == nKey);
        }
    }
    return String_1400357E0(g_0000000141568C30, 0);
}
