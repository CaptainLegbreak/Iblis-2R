extern "C" unsigned long long __cdecl strlen(const char* psz);
#pragma intrinsic(strlen)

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
    virtual void Slot9(bool bValue);        // +0x48
    virtual void Slot10(bool bValue);       // +0x50
    virtual WidgetType* GetType();          // +0x58
};

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
// the length as a one-member struct, as its definition has it
struct Param2_140069E00
{
    unsigned long long value;
};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 tLength);   // 0x0000000140069E00

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

inline unsigned long long Length_140D13C90(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

inline const char* Localize_140D13C90(const StringView_1401EB9D0& tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

struct Panel_140D13C90 : Widget
{
    char unk0x008[0x168 - 0x8];
    Widget* pTimerLabel;                    // 0x168
    char unk0x170[0x8];
    String_140035890 tTitle;                // 0x178
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140D13C90(Panel_140D13C90* pPanel, const char* szName)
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

// Finds the timer label, sets the title to the localized "Lord of Terror died" text and resets the label.
// 0x0000000140D13C90
void sub_0000000140D13C90(Panel_140D13C90* pPanel)
{
    pPanel->pTimerLabel = FindTyped_140D13C90<sub_0000000140675C90>(pPanel, "TimerLabel");
    const char* pText = Localize_140D13C90({ "LordofTerrordied", 16 });
    String_140035890* pTitle = &pPanel->tTitle;
    sub_0000000140069E00(pTitle, pText, { Length_140D13C90(pText) });
    if (pPanel->pTimerLabel)
    {
        pPanel->pTimerLabel->Slot9(false);
        pPanel->pTimerLabel->Slot10(false);
    }
}
