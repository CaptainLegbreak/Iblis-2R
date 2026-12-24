struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};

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
    virtual WidgetType* GetType();          // +0x58
};

struct Panel_140C4B910 : Widget
{
    char unk0x008[0x460 - 0x8];
    char aExitName[0x30];                   // 0x460, a string
    char unk0x490[0x568 - 0x490];
    Widget* pEntryCompletionProgressBar;    // 0x568
    Widget* pEntryCompletionText;           // 0x570
    Widget* pEntrySlot;                     // 0x578
    Widget* pRewardAnimation;               // 0x580
    Widget* pToggleSkillCheck;              // 0x588
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140605420();   // 0x0000000140605420
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_000000014060C380();   // 0x000000014060C380
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void* sub_0000000140477D70(const StringView_1401A9400* pKey);   // 0x0000000140477D70
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

inline unsigned long long LengthOf(const char* pText) { return *pText ? strlen(pText) : 0; }

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140C4B910(Panel_140C4B910* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}
// Gives the panel the translated text that names its way out.
inline void SetExitName(Panel_140C4B910* pPanel, const StringView_1401A9400& tKey)
{
    const char* const pText = (const char*)sub_0000000140477D70(&tKey);
    const String tText(pText, LengthOf(pText));
    ((String_1400357E0*)(pPanel->aExitName))->assign(tText.pData, tText.nSize);
}

// Looks up the panel's child widgets by name, then sets the name of its way out.
// 0x0000000140C4B910
void sub_0000000140C4B910(Panel_140C4B910* pPanel)
{
    pPanel->pToggleSkillCheck = FindTyped_140C4B910<sub_000000014060BB50>(pPanel, "ToggleSkillCheck");
    pPanel->pEntryCompletionProgressBar = FindTyped_140C4B910<sub_0000000140605420>(pPanel, "EntryCompletionProgressBar");
    pPanel->pEntryCompletionText = FindTyped_140C4B910<sub_00000001406063D0>(pPanel, "EntryCompletionText");
    pPanel->pEntrySlot = FindTyped_140C4B910<sub_00000001405FC540>(pPanel, "EntrySlot");
    pPanel->pRewardAnimation = FindTyped_140C4B910<sub_000000014060C380>(pPanel, "RewardAnimation");
    SetExitName(pPanel, StringView_1401A9400{ "ChronicleRewardsReturnToChronicle", sizeof("ChronicleRewardsReturnToChronicle") - 1 });
}
