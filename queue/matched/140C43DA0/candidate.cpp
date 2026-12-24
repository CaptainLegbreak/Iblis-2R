struct String_14005CEA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18
};
void sub_000000014005CDB0(String_14005CEA0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
String_14005CEA0* sub_000000014005ECC0(String_14005CEA0* pString, const char* pFormat, ...);   // 0x000000014005ECC0

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
const char* sub_0000000140130810(unsigned int nCommand, int nSlot, int nFlags);   // 0x0000000140130810

#pragma pack(push, 2)
struct Entry14006F640
{
    unsigned int nKey;       // 0x00
    unsigned short nKind;    // 0x04
    unsigned int nState;     // 0x06
};
#pragma pack(pop)
extern char g_00000001418FA580[];   // 0x00000001418FA580

struct Command_140C43DA0
{
    unsigned int nCommand;                  // 0x00
    char pad04[0x0C];
};
extern const Command_140C43DA0 g_00000001415CCDA8[];   // 0x00000001415CCDA8

static __forceinline Entry14006F640* FindBinding_140C43DA0(unsigned int nCommand, unsigned int nSlot)
{
    Entry14006F640* pEntries = (Entry14006F640*)g_00000001418FA580;
    for (int i = 0; i < 138; ++i)
    {
        Entry14006F640* p = &pEntries[i];
        if (p->nKey == nCommand && p->nState == nSlot)
            return p;
    }
    return nullptr;
}

struct Button_140C43DA0
{
    char pad000[0xA88];
    int nIndex;                             // 0xA88
    char padA8C[4];
    const char* pText;                      // 0xA90
    unsigned long long nTextLength;         // 0xA98

    String_14005CEA0 sub_0000000140C43DA0();
};

// The button's tooltip: its text, followed by the primary and the secondary hotkey of its command when bound
// (command 0x45 has none).
// 0x0000000140C43DA0
String_14005CEA0 Button_140C43DA0::sub_0000000140C43DA0()
{
    String_14005CEA0 tResult;
    sub_000000014005CDB0(&tResult, pText, nTextLength);
    unsigned int nCommand = g_00000001415CCDA8[nIndex].nCommand;
    if (nCommand == 0x45)
        return tResult;
    StringView_1401A9400 tKey("minipanelspecial", 0x10);
    const char* szFormat = (const char*)sub_0000000140477D70(&tKey);
    Entry14006F640* pPrimary = FindBinding_140C43DA0(nCommand, 1);
    if (pPrimary && pPrimary->nKind != 0xFFFF)
        sub_000000014005ECC0(&tResult, szFormat, sub_0000000140130810(nCommand, 1, 0));
    Entry14006F640* pSecondary = FindBinding_140C43DA0(nCommand, 0);
    if (pSecondary && pSecondary->nKind != 0xFFFF)
        sub_000000014005ECC0(&tResult, szFormat, sub_0000000140130810(nCommand, 0, 0));
    return tResult;
}
