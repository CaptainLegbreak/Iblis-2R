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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

struct Widget;
struct Screen_140CEDB00
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80

inline unsigned long long Length_140CAC8B0(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline const char* GetText_140CAC8B0(StringView_1401EB9D0 tName)
{
    return (const char*)sub_00000001404C3C50(&tName);
}

struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_140CAC8B0 {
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

struct Object_0000000140667550;
struct Entry_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550*, const char*);   // 0x0000000140667550
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

__forceinline bool IsA_140CAC8B0(Widget_140CAC8B0* pWidget, WidgetType* pExpected)
{
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return true;
    }
    return false;
}

struct PartyPanel_140CAC8B0
{
    char unk000[0x1E8];
    unsigned short nPartyId;                // 0x1E8
};

// Shows the party panel's leave button only while the player is in a party; with a controller, sets or clears the
// first controller prompt to "leave party" instead.
// 0x0000000140CAC8B0
void sub_0000000140CAC8B0(PartyPanel_140CAC8B0* pPanel)
{
    if (!g_0000000141EBE4B7)
    {
        Widget_140CAC8B0* pButton = (Widget_140CAC8B0*)UI_FindDescendantByName((Object_0000000140667550*)pPanel, "LeavePartyButton");
        if (pButton && IsA_140CAC8B0(pButton, sub_000000014066C0A0()))
        {
            pButton->SetEnabled(pPanel->nPartyId != 0xFFFF);
            pButton->SetVisible(pPanel->nPartyId != 0xFFFF);
        }
        return;
    }

    Screen_140CEDB00* pScreen = (Screen_140CEDB00*)sub_000000014018B0C0();
    if (!pScreen)
        return;
    Widget* pWidget = pScreen->pWidget;
    if (!pWidget)
        return;
    if (pPanel->nPartyId != 0xFFFF)
    {
        const char* pszText = GetText_140CAC8B0({ "PartyPanelLeaveButton", 0x15 });
        String_140035890 tText;
        sub_000000014005CDA0(&tText, pszText, Length_140CAC8B0(pszText));
        sub_0000000140670C80(pWidget, 1, tText);
    }
    else
        sub_0000000140670F90((Handler_140670F90*)pWidget, 1);
}
