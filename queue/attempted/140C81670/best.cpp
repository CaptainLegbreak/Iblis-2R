// iblis: std:c++17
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
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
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
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    D2UIRectStrc GetRect() const;
};

// The verified body, here because the link knew which registers it leaves alone.
// 0x00000001405F8000
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}
struct sub_0000000140154A50_Node;
float sub_0000000140154A50(sub_0000000140154A50_Node* pNode);   // 0x0000000140154A50
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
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
    char unk0x08[0x28];
    Widget* m_parent;                       // 0x30
    char unk0x38[0x1A];
    bool m_fitToParent;                     // 0x52
    char unk0x53[0x1D];
    D2UIRectStrc m_rect;                    // 0x70
    float m_scale;                          // 0x80

    __forceinline float GetScale() const { return (m_parent ? sub_0000000140154A50((sub_0000000140154A50_Node*)m_parent) : 1.0f) * m_scale; }
    __forceinline D2UIRectStrc GetRect() const
    {
        if (m_fitToParent)
        {
            const D2UIRectStrc tParentRect = ((const D2UIWidgetStrc*)m_parent)->GetRect();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }
        return m_rect;
    }
    __forceinline void SetRect(const D2UIRectStrc& tRect) { m_rect.tPosition.nX = tRect.tPosition.nX; m_rect.tPosition.nY = tRect.tPosition.nY; m_rect.tSize.nX = tRect.tSize.nX; m_rect.tSize.nY = tRect.tSize.nY; }
    __forceinline void SetHeight(int nHeight) { m_rect.tSize.nY = nHeight; }
    __forceinline void SetY(int nY) { m_rect.tPosition.nY = nY; }
};
struct TextBoxWidget : Widget
{
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
    // iblis: differs the class is named after the widget here
    D2UIRectStrc sub_0000000140606800();   // 0x0000000140606800
    __forceinline void SetText(StringView tNew) { tText.assign(tNew.pData, tNew.nSize); sub_0000000140607800(); }
};
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
Widget* sub_00000001406100A0(void* pQueue);   // 0x00000001406100A0
// iblis: differs the list hands back the item it added
template <class T> __forceinline T* Cast(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* const pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return static_cast<T*>(pWidget);
        }
    }
    return nullptr;
}
// A string another function hands back.
struct Text : String_1400357E0
{
    Text(const Text&);
    __forceinline StringView View() const { return { pData, nSize }; }
};
struct AdvancedStatsPanel;
struct StatLine;
struct AdvancedStatsPanel : Widget
{
    char unk0x88[0xE8];
    void* m_list;                           // 0x170
    char unk0x178[0x60];
    int m_padding;                          // 0x1D8

    Text sub_0000000140C819F0(const StatLine* pLine);   // 0x0000000140C819F0
    void AddStat(const StatLine* pLine);
};

// Adds a line to the list, as high as its text needs.
// 0x0000000140C81670
void AdvancedStatsPanel::AddStat(const StatLine* pLine)
{
    Widget* const pItem = sub_00000001406100A0(m_list);
    TextBoxWidget* const textbox = Cast<TextBoxWidget>(sub_00000001405F7C10(pItem, "StatText"), sub_00000001406063D0);
    if (textbox)
    {
        textbox->SetText(sub_0000000140C819F0(pLine).View());
        const float fScale = GetScale();
        const int nHeight = (int)((float)textbox->sub_0000000140606800().tSize.nY / fScale);
        D2UIRectStrc tRect = textbox->GetRect();
        if (nHeight > tRect.tSize.nY)
            tRect.tSize.nY = nHeight;
        tRect.tPosition.nY += m_padding;
        textbox->SetRect(tRect);
        pItem->SetHeight(tRect.tSize.nY + m_padding * 2);
        if (Widget* const pContainer = sub_00000001405F7C10(pItem, "TextContainer"))
        {
            pContainer->SetHeight(tRect.tSize.nY);
            pContainer->SetY(tRect.tPosition.nY);
        }
    }
}
