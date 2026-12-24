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

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_0000000140C3B910();   // 0x0000000140C3B910

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();
    char unk0x08[0x49];
    bool visible;                               // 0x51
};
struct Screen_140C7F420
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
bool sub_0000000140C3D320(Widget* pWidget, int nIndex);   // 0x0000000140C3D320
const char* sub_000000014008FF60(int);   // 0x000000014008FF60

struct QuestPanel_140C7F420;
struct Focus_140C7F420
{
    char pad000[0x190];
    QuestPanel_140C7F420* pFocused;             // 0x190
};
struct UI
{
    char pad0x00[0xD0];
    Focus_140C7F420* group;                     // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

struct QuestPanel_140C7F420
{
    char pad000[0x57A];
    bool bDialogueOpen;                         // 0x57A
};

inline unsigned long long Length_140C7F420(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline bool IsA_140C7F420(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Sets controller prompt 0 to "replay quest dialogue" while the focused quest panel's dialogue is closed and panel 14
// has a quest to replay; otherwise clears that prompt.
// 0x0000000140C7F420
void sub_0000000140C7F420(QuestPanel_140C7F420* pPanel)
{
    Screen_140C7F420* pScreen = (Screen_140C7F420*)sub_0000000140156960();
    if (!pScreen)
        return;
    Widget* pPrompts = pScreen->pWidget;
    if (!pPrompts)
        return;
    Widget* pLog;
    bool bCanReplay = g_0000000141E076A8
        && (pLog = sub_0000000140620140(g_0000000141E076A8, sub_000000014008FF60(0xe)))
        && IsA_140C7F420(pLog, sub_0000000140C3B910()) && pLog->visible && sub_0000000140C3D320(pLog, 0);
    if (g_0000000141E076A8->group->pFocused == pPanel && !pPanel->bDialogueOpen && bCanReplay)
    {
        StringView_1401A9400 tName = { "playQuestDialogue", 0x11 };
        const char* pszText = (const char*)sub_0000000140477D70(&tName);
        String_1400357E0 tText;
        sub_000000014005CDB0(&tText, pszText, Length_140C7F420(pszText));
        sub_00000001406013D0(pPrompts, 0, tText);
    }
    else
        sub_00000001406016E0((Handler_1406016E0*)pPrompts, 0);
}
