extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Target_0000000140CB3B10
{
    char aUnk00[0x88];
    char tName[1];   // 0x88
};

struct Setting_140D0DEC0
{
    char pad0[0x30];
    int nValue;                             // 0x30
};

struct Panel_140D0DEC0
{
    char pad0[0x170];
    Setting_140D0DEC0** ppSetting;          // 0x170
    char pad178[0x1F0 - 0x178];
    Target_0000000140CB3B10* pText;         // 0x1F0
};

void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0

// Sets the gold description text to the "show" or "hide" loot-filter string, matching the setting.
// 0x0000000140D0DEC0
void sub_0000000140D0DEC0(Panel_140D0DEC0* pPanel)
{
    Setting_140D0DEC0* pSetting = *pPanel->ppSetting;
    if (!pSetting)
        return;
    Target_0000000140CB3B10* pText = pPanel->pText;
    StringView_1401EB9D0 tName;
    const char* szName = "LootFilterShowGoldDesc";
    if (pSetting->nValue != 0)
        szName = "LootFilterHideGoldDesc";
    tName.pData = szName;
    tName.nSize = 0x16;
    const char* szText = static_cast<const char*>(sub_00000001404C3C50(&tName));
    unsigned long long nLength = *szText ? strlen(szText) : 0;
    sub_0000000140069E00(pText->tName, szText, nLength);
    sub_00000001406770C0(pText);
}
