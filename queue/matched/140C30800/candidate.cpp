#include <cstring>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

struct Widget;
struct Screen_140C6CF70
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0

inline unsigned long long Length_140C30800(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline const char* GetText_140C30800(StringView_1401A9400 tName)
{
    return (const char*)sub_0000000140477D70(&tName);
}

struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_140C30800 {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void SetEnabled(bool bValue) = 0;   // 0x48
    virtual void SetVisible(bool bValue) = 0;   // 0x50
    virtual WidgetType* type() = 0;             // 0x58
};

struct Object_00000001405F7C10;
struct Entry_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10*, const char*);   // 0x00000001405F7C10
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

__forceinline bool IsA_140C30800(Widget_140C30800* pWidget, WidgetType* pExpected)
{
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return true;
    }
    return false;
}

struct PartyPanel_140C30800
{
    char unk000[0x1E8];
    unsigned short nPartyId;                // 0x1E8
};

// Shows the party panel's leave button only while the player is in a party; with a controller, sets or clears the
// first controller prompt to "leave party" instead.
// 0x0000000140C30800
void sub_0000000140C30800(PartyPanel_140C30800* pPanel)
{
    if (!g_0000000141DCF25F)
    {
        Widget_140C30800* pButton = (Widget_140C30800*)UI_FindDescendantByName((Object_00000001405F7C10*)pPanel, "LeavePartyButton");
        if (pButton && IsA_140C30800(pButton, sub_00000001405FC760()))
        {
            pButton->SetEnabled(pPanel->nPartyId != 0xFFFF);
            pButton->SetVisible(pPanel->nPartyId != 0xFFFF);
        }
        return;
    }

    Screen_140C6CF70* pScreen = (Screen_140C6CF70*)sub_0000000140156960();
    if (!pScreen)
        return;
    Widget* pWidget = pScreen->pWidget;
    if (!pWidget)
        return;
    if (pPanel->nPartyId != 0xFFFF)
    {
        const char* pszText = GetText_140C30800({ "PartyPanelLeaveButton", 0x15 });
        String_1400357E0 tText;
        sub_000000014005CDB0(&tText, pszText, Length_140C30800(pszText));
        sub_00000001406013D0(pWidget, 1, tText);
    }
    else
        sub_00000001406016E0((Handler_1406016E0*)pWidget, 1);
}
