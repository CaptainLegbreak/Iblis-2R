// iblis: std:c++17
#include <string.h>
// The skill bar makes its sixteen slots: a copy of the template for each, named by its number and the template's name.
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
    __forceinline String_1400357E0(String_1400357E0&& tOther);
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
__forceinline String_1400357E0::String_1400357E0(String_1400357E0&& tOther)
{
    char* pText = tOther.pData;
    if (!tOther.bNotOwned)
    {
        bNotOwned = 0;
        pData = pText;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nSize = 0;
        tOther.pData = tOther.aBuffer;
        tOther.nCapacity = 0xF;
        tOther.bNotOwned = 1;
        tOther.pData[0] = 0;
    }
    else
        sub_000000014005CDB0(this, pText, tOther.nSize);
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

    const char* name;                       // 0x08
    char pad10[0x50 - 0x10];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the root and the found child are widgets here
WidgetType* sub_0000000140186C90();   // 0x0000000140186C90
String_1400357E0 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00
// iblis: differs the same object under the type this unit uses
String_1400357E0* sub_000000014005EE20(String_1400357E0* pString, unsigned long long nAt, const char* pText, unsigned long long nCount);   // 0x000000014005EE20
struct Node_1405F7B30;
struct Context_1405F7B30;
Node_1405F7B30* sub_00000001405F7B30(Context_1405F7B30* pContext, Node_1405F7B30* pSource, Node_1405F7B30* pParent);   // 0x00000001405F7B30
struct Panel_140C745B0 : Widget
{
    char pad68[0x190 - 0x68];
    Widget* aSlots[16];                     // 0x190
};
inline String_1400357E0 operator+(const char* szLeft, String_1400357E0&& tRight)
{
    return static_cast<String_1400357E0&&>(*sub_000000014005EE20(&tRight, 0, szLeft, *szLeft ? strlen(szLeft) : 0));
}

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140C745B0(Widget* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140C745B0
void sub_0000000140C745B0(Panel_140C745B0* pPanel)
{
    Widget* pTemplate = FindTyped_140C745B0<WidgetType, sub_0000000140186C90>(pPanel, "SkillBindTemplate");
    if (!pTemplate)
        return;
    pTemplate->SetVisible(false);
    pTemplate->SetEnabled(false);
    for (int i = 0; i < 16; ++i)
    {
        const String_1400357E0 tName = pTemplate->name + sub_0000000140B4AD00(i);
        pPanel->aSlots[i] = reinterpret_cast<Widget*>(sub_00000001405F7B30(reinterpret_cast<Context_1405F7B30*>(pPanel), reinterpret_cast<Node_1405F7B30*>(pTemplate), reinterpret_cast<Node_1405F7B30*>(const_cast<char*>(tName.pData))));
    }
}
