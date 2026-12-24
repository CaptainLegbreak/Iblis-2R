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

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_000000014060F1E0();   // 0x000000014060F1E0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140611340(Widget* pPanel, const char* szName)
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

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Entry_140611120
{
    unsigned long long pFirst;              // 0x00
    unsigned long long pSecond;             // 0x08
    void* pOwned;                           // 0x10
    bool bFlag;                             // 0x18
};
struct Holder_140611120;
void sub_0000000140611120(Holder_140611120* pHolder, Entry_140611120* pSource);   // 0x0000000140611120
struct Widget_140611D70;
void sub_0000000140611D70(Widget_140611D70* pRoot, bool bValue);   // 0x0000000140611D70
struct Panel_140611340;
void sub_0000000140612ED0(Panel_140611340* pThis);   // 0x0000000140612ED0

struct Panel_140611340 : Widget
{
    char unk0x008[0x12C8 - 0x8];
    Widget* pSuggestList;                   // 0x12C8
};

// Looks up the autocomplete list. When it is there, sends it the select-option message and hides the panel's own
// list; then runs the next setup step.
// 0x0000000140611340
void sub_0000000140611340(Panel_140611340* pThis)
{
    Widget* pList = FindTyped_140611340<sub_000000014060F1E0>(pThis, "AutoSuggestList");
    if (pList)
    {
        pThis->pSuggestList = pList;
        unsigned long long nAction = sub_000000014005FAB0("electAutocompleteOption", 0xaf640e4c86024182ull);
        unsigned long long nTarget = sub_000000014005FAB0("utocompleteInputTextboxMessage", 0xaf63fc4c860222ecull);
        Entry_140611120 tMessage;
        tMessage.pOwned = 0;
        tMessage.bFlag = true;
        tMessage.pFirst = nTarget;
        tMessage.pSecond = nAction;
        sub_0000000140611120(reinterpret_cast<Holder_140611120*>(pList), &tMessage);
        if (tMessage.pOwned)
            ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(tMessage.pOwned);
        sub_0000000140611D70(reinterpret_cast<Widget_140611D70*>(pThis), false);
    }
    else
        pThis->pSuggestList = 0;
    sub_0000000140612ED0(pThis);
}
