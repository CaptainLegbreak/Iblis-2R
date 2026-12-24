#include <cstring>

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
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct TextString : String_1400357E0
{
    __forceinline TextString(const char* szText)
    {
        sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
    }
    __forceinline TextString(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    __forceinline ~TextString()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Message_140496160
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    const char* szValue;                    // 0x10
    bool bHasValue;                         // 0x18

    const char* GetValue() const { return szValue && bHasValue ? szValue : nullptr; }
};
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                    // 0x10
};
struct Widget
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual WidgetType* GetType() = 0;
    char unk0x08[0x80];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the same object under the type this unit uses

struct Panel_140496390
{
    char unk0x00[0x168];
    bool b168;                              // 0x168
    Widget* pBody;                          // 0x170
};
void sub_0000000140496A80(Panel_140496390* pThis, const String_1400357E0* pText);   // 0x0000000140496A80
void sub_0000000140497070(Panel_140496390* pThis, const String_1400357E0* pText);   // 0x0000000140497070
void sub_00000001404969E0(Panel_140496390* pThis, const String_1400357E0* pText);   // 0x00000001404969E0
// iblis: differs the same object under the type this unit uses
void sub_00000001404974F0(Panel_140496390* pThis);   // 0x00000001404974F0

inline Widget* UI_FindTextWidget(Widget* pRoot, const char* szName)
{
    if (!pRoot)
        return nullptr;
    Widget* pWidget = UI_FindDescendantByName(pRoot, szName);
    if (pWidget)
    {
        WidgetType* pTextType = sub_00000001406063D0();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pTextType)
                return pWidget;
        }
    }
    return nullptr;
}

inline void UI_SetText(Widget* pWidget, const String_1400357E0& tText)
{
    if (pWidget)
    {
        sub_00000001400648B0(&pWidget->tText, tText.pData, tText.nSize);
        pWidget->sub_0000000140607800();
    }
}

// Takes a value the panel's page sends: title, image, body or link, and shows the panel anew.
// 0x0000000140496390
void sub_0000000140496390(Panel_140496390* pThis, const Message_140496160* pMessage)
{
    switch (pMessage->nAction)
    {
    case 0xD6226155809849AD:
    {
        TextString tText(pMessage->GetValue());
        sub_0000000140496A80(pThis, &tText);
        break;
    }
    case 0xCC5CCC5564E676B1:
        pThis->b168 = true;
        return;
    case 0x9C88F65A12768394:
    {
        TextString tText(pMessage->GetValue());
        sub_0000000140497070(pThis, &tText);
        break;
    }
    case 0x65FFE20903D68505:
    {
        TextString tText(pMessage->GetValue());
        UI_SetText(UI_FindTextWidget(pThis->pBody, "CommunityLinkBodyText"), tText);
        break;
    }
    case 0x5D6970B8F3CFB821:
    {
        TextString tText(pMessage->GetValue());
        sub_00000001404969E0(pThis, &tText);
        break;
    }
    default:
        return;
    }
    sub_00000001404974F0(pThis);
}
