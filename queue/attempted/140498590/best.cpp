extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_140621430
{
    unsigned long long nAction;     // 0x00
    unsigned long long nTarget;     // 0x08
    void* pData;                    // 0x10
    bool bFlag;                     // 0x18
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_140621430* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Allocator_140621430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1405E7EA0)
extern char g_0000000141998D18[];   // 0x0000000141998D18


struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct D2UIPointStrc
{
    int nX;
    int nY;

    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
    D2UIPointStrc& operator=(const D2UIPointStrc& tOther) { const int x = tOther.nX; const int y = tOther.nY; nX = x; nY = y; return *this; }
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {}
    D2UIRectStrc(D2UIPointStrc tPosition_, D2UIPointStrc tSize_) : tPosition(tPosition_), tSize(tSize_) {}
};
struct FloatPoint
{
    float fX;
    float fY;

    FloatPoint& operator=(const FloatPoint& tOther) { fX = tOther.fX; fY = tOther.fY; return *this; }
};

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
namespace {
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
    virtual WidgetType* GetType();
    const char* szName;                     // 0x08
    char unk0x10[0x20];
    Widget* pParent;                        // 0x30
    char unk0x38[0x10];
    FloatPoint tAnchor;                     // 0x48
    char unk0x50[2];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x1D];
    D2UIRectStrc tRect;                     // 0x70

    __forceinline void SetAnchor(FloatPoint tPoint)
    {
        tAnchor.fX = tPoint.fX;
        tAnchor.fY = tPoint.fY;
    }
    __forceinline void SetPosition(D2UIPointStrc tPosition)
    {
        tRect.tPosition.nX = tPosition.nX;
        tRect.tPosition.nY = tPosition.nY;
    }

    __declspec(noinline) D2UIRectStrc GetParentRect() const;   // 0x00000001405F8000
    __forceinline D2UIRectStrc GetRect() const
    {
        if (bFitToParent)
        {
            const D2UIPointStrc tSize = pParent->GetParentRect().tSize;
            return D2UIRectStrc(D2UIPointStrc(0, 0), D2UIPointStrc(tSize.nX, tSize.nY));
        }
        return tRect;
    }
};
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc Widget::GetParentRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParent = pParent->GetParentRect();
        return D2UIRectStrc(0, 0, tParent.tSize.nX, tParent.tSize.nY);
    }
    return tRect;
}
}
struct TextBoxWidget : Widget
{
    char unk0x80[8];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760

// Where a tooltip's parts go and what they say.
struct TutorialTooltipChildFormat
{
    String_1400357E0 tTitle;                // 0x00
    D2UIPointStrc tTitlePosition;           // 0x28
    String_1400357E0 tTitleText;            // 0x30
    D2UIRectStrc tTextRect;                 // 0x58
    String_1400357E0 tText;                 // 0x68
    D2UIPointStrc tConfirmPosition;         // 0x90
    D2UIPointStrc tDismissPosition;         // 0x98
    D2UIRectStrc tHighlightRect;            // 0xA0
    FloatPoint tTooltipAnchor;              // 0xB0
};
struct TutorialTooltipPanel : Widget
{
    char unk0x80[0x134];
    int nCurrent;                           // 0x1B4
    char unk0x1B8[0x23F0];
    TutorialTooltipChildFormat* pFormats;   // 0x25A8
    int nFormats;                           // 0x25B0
};

inline int Bottom(D2UIRectStrc tRect) { return tRect.tPosition.nY + tRect.tSize.nY; }
inline D2UIPointStrc BottomLeft(D2UIRectStrc tRect) { return D2UIPointStrc(tRect.tPosition.nX, tRect.tPosition.nY + tRect.tSize.nY); }
inline D2UIPointStrc BottomLeft2(const D2UIRectStrc& tRect) { return D2UIPointStrc(tRect.tPosition.nX, tRect.tPosition.nY + tRect.tSize.nY); }

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

inline void UI_SetText(Widget* pWidget, const String_1400357E0& tText)
{
    TextBoxWidget* pTextBox = static_cast<TextBoxWidget*>(pWidget);
    sub_00000001400648B0(&pTextBox->tText, tText.pData, tText.nSize);
    pTextBox->sub_0000000140607800();
}

inline void UI_ClosePanel(const Widget* pPanel)
{
    Message_140621430 tMessage;
    unsigned long long nTarget = HashName("ClosePanel");
    unsigned long long nAction = HashName("PanelManager");
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    if (const char* szName = pPanel->szName)
    {
        sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, szName, strlen(szName) + 1);
        tMessage.bFlag = true;
    }
    if (g_0000000141E076A8)
        g_0000000141E076A8->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_140621430*>(g_0000000141998D18)->Free(tMessage.pData);
}

// Lays the current tutorial tooltip out from its format: title, text, buttons and anchor; closes the panel after the last.
// 0x0000000140498590
void sub_0000000140498590(TutorialTooltipPanel* pThis)
{
    int nX = 0;
    int nY = 0;
    const int nCurrent = pThis->nCurrent;
    if (nCurrent < pThis->nFormats)
    {
        if (Widget* pTile = sub_00000001405F7C10(pThis, "TooltipTile"))
        {
            pTile->SetPosition(pThis->pFormats[nCurrent].tTitlePosition);
            const D2UIRectStrc tRect = pTile->GetRect();
            const D2UIPointStrc tPosition = tRect.tPosition;
            nX = tPosition.nX;
            nY = tPosition.nY + tRect.tSize.nY;
        }
        if (Widget* pTitle = UI_CastWidget(UI_FindDescendantByName(pThis, "Title"), sub_00000001406063D0))
            UI_SetText(pTitle, pThis->pFormats[pThis->nCurrent].tTitleText);
        if (Widget* pTile = sub_00000001405F7C10(pThis, "TutorialTextTile"))
        {
            pTile->tRect = pThis->pFormats[pThis->nCurrent].tTextRect;
            pTile->tRect.tPosition.nX = nX;
            pTile->tRect.tPosition.nY = nY;
        }
        if (Widget* pText = UI_CastWidget(UI_FindDescendantByName(pThis, "TutorialTextDescription"), sub_00000001406063D0))
            UI_SetText(pText, pThis->pFormats[pThis->nCurrent].tText);
        if (Widget* pConfirm = UI_CastWidget(UI_FindDescendantByName(pThis, "Confirm"), sub_00000001405FC760))
            pConfirm->SetPosition(pThis->pFormats[pThis->nCurrent].tConfirmPosition);
        if (Widget* pDismiss = UI_CastWidget(UI_FindDescendantByName(pThis, "Dismiss"), sub_00000001405FC760))
            pDismiss->SetPosition(pThis->pFormats[pThis->nCurrent].tDismissPosition);
        if (Widget* pBackground = sub_00000001405F7C10(pThis, "background"))
        {
            if (pThis->pFormats[pThis->nCurrent].tTooltipAnchor.fY >= 0.0f)
                pBackground->SetAnchor(pThis->pFormats[pThis->nCurrent].tTooltipAnchor);
        }
    }
    else
        UI_ClosePanel(pThis);
}
