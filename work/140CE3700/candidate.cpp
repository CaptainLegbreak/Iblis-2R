// 0x0000000140CE3700  sub_0000000140CE3700
// Dropdown setting row handler: checks the widget type, loads its setting, and syncs the setting text with the dropdown list.

#include <string.h>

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
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
};

struct Setting
{
    virtual void Slot0();
    virtual void Load();                    // +0x08
    bool bText;                             // 0x08
    int nValue;                             // 0x0C
    char szText[1];                         // 0x10
};

struct Binding_140CE3700
{
    char pad00[0x10];
    Setting* pSetting;                      // 0x10
    const char* szName;                     // 0x18
};

struct Root_140CE3700
{
    char pad000[0x1A1];
    bool bApply;                            // 0x1A1
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    __forceinline String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    __forceinline String_140035890& assign(const char* pText, unsigned long long nLength)
    {
        sub_0000000140069E00(this, pText, nLength);
        return *this;
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct StringView_140CE3700
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Panel_1406770C0;

struct Item_140CE3700 : Widget
{
    char pad68[0x7A0 - 0x68];
    String_140035890 tText;                 // 0x7A0
    char pad7C8[0x90E - 0x7C8];
    bool bHasSelection;                     // 0x90E
    bool bSelectionValid;                   // 0x90F
    char pad910[0x918 - 0x910];
    String_140035890 tSelection;            // 0x918
    char pad940[0x3594 - 0x940];
    int nCount;                             // 0x3594
    int nMode;                              // 0x3598

};

Widget* UI_FindDescendantByName(Root_140CE3700* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
int sub_00000001406C60D0(Item_140CE3700* pObject, const StringView_140CE3700* pText);   // 0x00000001406C60D0
void sub_00000001406C6170(Item_140CE3700* pObject, int nIndex);   // 0x00000001406C6170
void sub_00000001406770C0(Panel_1406770C0* pPanel);   // 0x00000001406770C0
void sub_00000001408241E0(Setting* pSetting);   // 0x00000001408241E0

// 0x0000000140CE3700
void sub_0000000140CE3700(Binding_140CE3700* pThis, Root_140CE3700* pRoot)
{
    Widget* pWidget = UI_FindDescendantByName(pRoot, pThis->szName);
    if (!pWidget)
        return;
    long long nType = (long long)sub_00000001406C5290();
    WidgetType* pType = pWidget->GetType();
    while (pType && (long long)pType != nType)
        pType = pType->parent;
    if (!pType)
        return;
    if (!pThis->pSetting)
        return;
    pThis->pSetting->Load();
    Item_140CE3700* pItem = reinterpret_cast<Item_140CE3700*>(pWidget);
    char* pText = pThis->pSetting->szText;
    String_140035890 tWidgetText = *reinterpret_cast<const String_140035890*>(reinterpret_cast<const char*>(pItem) + (!pItem->bHasSelection || !pItem->bSelectionValid ? 0x7A0ull : 0x918ull));
    if (strcmp(pText, tWidgetText.pData) != 0)
    {
        StringView_140CE3700 tView = { pText, *pText ? strlen(pText) : 0 };
        int nIndex = sub_00000001406C60D0(pItem, &tView);
        if (nIndex >= 0)
        {
            sub_00000001406C6170(pItem, nIndex);
        }
        else
        {
            String_140035890 tAdd(pText, *pText ? strlen(pText) : 0);
            pItem->tText.assign(tAdd.pData, tAdd.nSize);
            sub_00000001406770C0(reinterpret_cast<Panel_1406770C0*>(reinterpret_cast<char*>(pItem) + 0x718));
            pItem->nMode = -1;
        }
        {
            Setting* pSetting = pThis->pSetting;
            String_140035890 tCopy(pSetting->szText, *pSetting->szText ? strlen(pSetting->szText) : 0);
            unsigned long long nLength = strlen(tCopy.pData);
            if (nLength > 31)
                nLength = 31;
            memcpy(pSetting->szText, tCopy.pData, nLength);
            pSetting->szText[nLength] = 0;
        }
        if (pRoot->bApply)
            sub_00000001408241E0(pThis->pSetting);
    }
}
