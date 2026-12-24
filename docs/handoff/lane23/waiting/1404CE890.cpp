// iblis: std:c++17
#include <string.h>
// The main menu's messages: input, moving between its screens, the message of the day, and taking a character.
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* szText);
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_00000001404C3C50(&tKey);
}
struct Event_1404CE890
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    const char* pData;                      // 0x10
    bool bOwned;                            // 0x18

    const char* GetText() const { return pData && bOwned ? pData : nullptr; }
};
struct Menu_1404CE890;
void sub_00000001404CF340(Menu_1404CE890* pMenu, Event_1404CE890* pEvent);   // 0x00000001404CF340
void sub_00000001404CEA90(Menu_1404CE890* pMenu, Event_1404CE890* pEvent);   // 0x00000001404CEA90
void sub_00000001404CEFD0(Menu_1404CE890* pMenu, Event_1404CE890* pEvent);   // 0x00000001404CEFD0
void sub_00000001404D4050();   // 0x00000001404D4050
void sub_00000001404D4180();   // 0x00000001404D4180
struct Text_1404D43B0;
void sub_00000001404D43B0(void* pUnused, const Text_1404D43B0* pText);   // 0x00000001404D43B0
struct StringView_1401EB9D0;
struct MainMenu_1404D4500
{
    void SetMotdTitle(const StringView_1401EB9D0& tTitle);   // 0x00000001404D4500
};
struct Context_1404D3770
{
    void Use(int nArg);   // 0x00000001404D3770
};
extern "C" int __cdecl atoi(const char* szText);   // 0x00000001415762C0
struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

// 0x00000001404CE890
void sub_00000001404CE890(Menu_1404CE890* pMenu, Event_1404CE890* pEvent)
{
    switch (pEvent->nTarget)
    {
    case 0x4AE067C6248B6042ULL:             // "InputMessage"
        sub_00000001404CEA90(pMenu, pEvent);
        return;
    case 0x50AA4E1E5C7039F3ULL:             // "MainMenuHD"
        sub_00000001404CF340(pMenu, pEvent);
        return;
    case 0x598177B50745BA0BULL:             // "FrontEndNavigation"
        sub_00000001404CEFD0(pMenu, pEvent);
        return;
    case 0x0DE12ED29786F15BULL:             // "SystemMessage"
        if (pEvent->nEvent == 0x7462A9D35ED5D3FFULL)   // "GameUpdateRequired"
        {
            sub_00000001404D4050();
            sub_00000001404D4180();
        }
        return;
    case 0xD106C9EABF113DA5ULL:             // "NotificationMessage"
        switch (pEvent->nEvent)
        {
        case 0xCB430A6C42D94215ULL:         // "UpdateMessageOfTheDay"
        {
            String_140035890 tText(pEvent->GetText());
            sub_00000001404D43B0(pMenu, reinterpret_cast<const Text_1404D43B0*>(&tText));
            break;
        }
        case 0x0068FDB5DC7B4299ULL:         // "UpdateMessageOfTheDayTitle"
        {
            String_140035890 tTitle(pEvent->GetText());
            reinterpret_cast<MainMenu_1404D4500*>(pMenu)->SetMotdTitle(reinterpret_cast<const StringView_1401EB9D0&>(tTitle));
            break;
        }
        }
        return;
    case 0x806B5E5C05ADF4D8ULL:             // "CharacterSelect"
        if (pEvent->nEvent == HashName("LoadCharacter"))
            reinterpret_cast<Context_1404D3770*>(pMenu)->Use(atoi(pEvent->pData));
        break;
    }
    sub_00000001406678E0(reinterpret_cast<Widget*>(pMenu), pEvent);
}
