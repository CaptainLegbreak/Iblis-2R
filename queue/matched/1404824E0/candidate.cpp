// iblis: std:c++17
#include <string.h>
// The main menu's messages: input, moving between its screens, the message of the day, and taking a character.
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* szText);
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_0000000140477D70(&tKey);
}
struct Event_1404824E0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    const char* pData;                      // 0x10
    bool bOwned;                            // 0x18

    const char* GetText() const { return pData && bOwned ? pData : nullptr; }
};
struct Menu_1404824E0;
void sub_0000000140482F90(Menu_1404824E0* pMenu, Event_1404824E0* pEvent);   // 0x0000000140482F90
void sub_00000001404826E0(Menu_1404824E0* pMenu, Event_1404824E0* pEvent);   // 0x00000001404826E0
void sub_0000000140482C20(Menu_1404824E0* pMenu, Event_1404824E0* pEvent);   // 0x0000000140482C20
void sub_0000000140487930();   // 0x0000000140487930
void sub_0000000140487A60();   // 0x0000000140487A60
struct Text_140487C90;
void sub_0000000140487C90(void* pUnused, const Text_140487C90* pText);   // 0x0000000140487C90
struct StringView_1401A9400;
struct MainMenu_140487DE0
{
    void SetMotdTitle(const StringView_1401A9400& tTitle);   // 0x0000000140487DE0
};
struct Context_140487070
{
    void Use(int nArg);   // 0x0000000140487070
};
extern "C" int __cdecl atoi(const char* szText);   // 0x00000001414E7C80
struct Widget;
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0

// 0x00000001404824E0
void sub_00000001404824E0(Menu_1404824E0* pMenu, Event_1404824E0* pEvent)
{
    switch (pEvent->nTarget)
    {
    case 0x4AE067C6248B6042ULL:             // "InputMessage"
        sub_00000001404826E0(pMenu, pEvent);
        return;
    case 0x50AA4E1E5C7039F3ULL:             // "MainMenuHD"
        sub_0000000140482F90(pMenu, pEvent);
        return;
    case 0x598177B50745BA0BULL:             // "FrontEndNavigation"
        sub_0000000140482C20(pMenu, pEvent);
        return;
    case 0x0DE12ED29786F15BULL:             // "SystemMessage"
        if (pEvent->nEvent == 0x7462A9D35ED5D3FFULL)   // "GameUpdateRequired"
        {
            sub_0000000140487930();
            sub_0000000140487A60();
        }
        return;
    case 0xD106C9EABF113DA5ULL:             // "NotificationMessage"
        switch (pEvent->nEvent)
        {
        case 0xCB430A6C42D94215ULL:         // "UpdateMessageOfTheDay"
        {
            String_1400357E0 tText(pEvent->GetText());
            sub_0000000140487C90(pMenu, reinterpret_cast<const Text_140487C90*>(&tText));
            break;
        }
        case 0x0068FDB5DC7B4299ULL:         // "UpdateMessageOfTheDayTitle"
        {
            String_1400357E0 tTitle(pEvent->GetText());
            reinterpret_cast<MainMenu_140487DE0*>(pMenu)->SetMotdTitle(reinterpret_cast<const StringView_1401A9400&>(tTitle));
            break;
        }
        }
        return;
    case 0x806B5E5C05ADF4D8ULL:             // "CharacterSelect"
        if (pEvent->nEvent == HashName("LoadCharacter"))
            reinterpret_cast<Context_140487070*>(pMenu)->Use(atoi(pEvent->pData));
        break;
    }
    sub_00000001405F7FA0(reinterpret_cast<Widget*>(pMenu), pEvent);
}
