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

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140CB6A90();   // 0x0000000140CB6A90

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
    virtual EnumType_000000014014D5A0* GetType();
    char unk0x08[0x49];
    bool visible;                               // 0x51
};
struct Screen_140D01790
{
    char _unk0x00[0x440];
    Widget* pWidget;            // 0x440
};
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670C80(Widget* pWidget, int nIndex, const String_140035890& tText);   // 0x0000000140670C80
struct Handler_140670F90;
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
bool sub_0000000140CB8560(Widget* pWidget, int nIndex);   // 0x0000000140CB8560
const char* sub_00000001400A0720(int);   // 0x00000001400A0720

struct QuestPanel_140D01790;
struct Focus_140D01790
{
    char pad000[0x190];
    QuestPanel_140D01790* pFocused;             // 0x190
};
struct UI
{
    char pad0x00[0xD0];
    Focus_140D01790* group;                     // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

struct QuestPanel_140D01790
{
    char pad000[0x57A];
    bool bDialogueOpen;                         // 0x57A
};

inline unsigned long long Length_140D01790(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

__forceinline bool IsA_140D01790(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Sets controller prompt 0 to "replay quest dialogue" while the focused quest panel's dialogue is closed and panel 14
// has a quest to replay; otherwise clears that prompt.
// 0x0000000140D01790
void sub_0000000140D01790(QuestPanel_140D01790* pPanel)
{
    Screen_140D01790* pScreen = (Screen_140D01790*)sub_000000014018B0C0();
    if (!pScreen)
        return;
    Widget* pPrompts = pScreen->pWidget;
    if (!pPrompts)
        return;
    Widget* pLog;
    bool bCanReplay = g_0000000141EF6910
        && (pLog = sub_000000014068FC60(g_0000000141EF6910, sub_00000001400A0720(0xe)))
        && IsA_140D01790(pLog, sub_0000000140CB6A90()) && pLog->visible && sub_0000000140CB8560(pLog, 0);
    if (g_0000000141EF6910->group->pFocused == pPanel && !pPanel->bDialogueOpen && bCanReplay)
    {
        StringView_1401EB9D0 tName = { "playQuestDialogue", 0x11 };
        const char* pszText = (const char*)sub_00000001404C3C50(&tName);
        String_140035890 tText;
        sub_000000014005CDA0(&tText, pszText, Length_140D01790(pszText));
        sub_0000000140670C80(pPrompts, 0, tText);
    }
    else
        sub_0000000140670F90((Handler_140670F90*)pPrompts, 0);
}
