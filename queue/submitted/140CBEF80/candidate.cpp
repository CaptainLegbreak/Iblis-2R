struct String_14005CEC0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18
};
void sub_000000014005CDA0(String_14005CEC0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_14005CEC0* sub_000000014005EE10(String_14005CEC0* pString, const char* pFormat, ...);   // 0x000000014005EE10

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
const char* sub_000000014015B830(unsigned int nCommand, int nSlot, int nFlags);   // 0x000000014015B830

#pragma pack(push, 2)
struct Entry14007A650
{
    unsigned int nKey;       // 0x00
    unsigned short nKind;    // 0x04
    unsigned int nState;     // 0x06
};
#pragma pack(pop)
extern char g_00000001419E95F0[];   // 0x00000001419E95F0

struct Command_140CBEF80
{
    unsigned int nCommand;                  // 0x00
    char pad04[0x0C];
};
extern const Command_140CBEF80 g_00000001416B2D18[];   // 0x00000001416B2D18

static __forceinline Entry14007A650* FindBinding_140CBEF80(unsigned int nCommand, unsigned int nSlot)
{
    Entry14007A650* pEntries = (Entry14007A650*)g_00000001419E95F0;
    for (int i = 0; i < 138; ++i)
    {
        Entry14007A650* p = &pEntries[i];
        if (p->nKey == nCommand && p->nState == nSlot)
            return p;
    }
    return nullptr;
}

struct Button_140CBEF80
{
    char pad000[0xA88];
    int nIndex;                             // 0xA88
    char padA8C[4];
    const char* pText;                      // 0xA90
    unsigned long long nTextLength;         // 0xA98

    String_14005CEC0 sub_0000000140CBEF80();
};

// The button's tooltip: its text, followed by the primary and the secondary hotkey of its command when bound
// (command 0x45 has none).
// 0x0000000140CBEF80
String_14005CEC0 Button_140CBEF80::sub_0000000140CBEF80()
{
    String_14005CEC0 tResult;
    sub_000000014005CDA0(&tResult, pText, nTextLength);
    unsigned int nCommand = g_00000001416B2D18[nIndex].nCommand;
    if (nCommand == 0x45)
        return tResult;
    StringView_1401EB9D0 tKey("minipanelspecial", 0x10);
    const char* szFormat = (const char*)sub_00000001404C3C50(&tKey);
    Entry14007A650* pPrimary = FindBinding_140CBEF80(nCommand, 1);
    if (pPrimary && pPrimary->nKind != 0xFFFF)
        sub_000000014005EE10(&tResult, szFormat, sub_000000014015B830(nCommand, 1, 0));
    Entry14007A650* pSecondary = FindBinding_140CBEF80(nCommand, 0);
    if (pSecondary && pSecondary->nKind != 0xFFFF)
        sub_000000014005EE10(&tResult, szFormat, sub_000000014015B830(nCommand, 0, 0));
    return tResult;
}
