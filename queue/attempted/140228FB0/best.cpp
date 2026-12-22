struct D2UIPointStrc
{
    int nX;
    int nY;
    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08
    D2UIRectStrc() = default;
    D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {}
};

struct EnumType_000000014014D5A0
{
    const void* pVtbl;
    char pad08[0x10 - 0x08];
    EnumType_000000014014D5A0* pBase;       // 0x10
};

struct D2UIWidgetStrc;
struct WidgetVtbl_140228FB0
{
    void* aSlots[11];
    EnumType_000000014014D5A0* (*GetType)(D2UIWidgetStrc* pThis);   // 0x58
};

struct D2UIWidgetStrc
{
    WidgetVtbl_140228FB0* pVtbl;            // 0x00
    char _unk0x08[0x30 - 0x08];
    D2UIWidgetStrc* pParent;                // 0x30
    char _unk0x38[0x52 - 0x38];
    bool bFitToParent;                      // 0x52
    char _unk0x53[0x70 - 0x53];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const;           // 0x0000000140667940
};

struct Widget;
struct D2Object140D33A80Strc;
Widget* sub_0000000140667600(Widget* root, const char* name);   // 0x0000000140667600
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550
EnumType_000000014014D5A0* sub_0000000140681A50();   // 0x0000000140681A50
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90

__forceinline bool IsA(D2UIWidgetStrc* pWidget, EnumType_000000014014D5A0* pType)
{
    for (EnumType_000000014014D5A0* p = pWidget->pVtbl->GetType(pWidget); p; p = p->pBase)
    {
        if (p == pType)
            return true;
    }
    return false;
}

__forceinline D2UIRectStrc GetRectOf(D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return pWidget->pParent->GetRect();
    return pWidget->tRect;
}

struct ChatPanel_140228FB0
{
    char pad000[0x170];
    D2UIWidgetStrc* pInputBox;              // 0x170
    D2UIWidgetStrc* pChannelName;           // 0x178
    int nInputWidth;                        // 0x180

    void BindWidgets();
};

// Finds the chat panel's input box and channel name widgets and records the width they take together.
// 0x0000000140228FB0
void ChatPanel_140228FB0::BindWidgets()
{
    D2UIWidgetStrc* pInput = (D2UIWidgetStrc*)sub_0000000140667600((Widget*)this, "InputBox");
    if (pInput && !IsA(pInput, sub_0000000140681A50()))
        pInput = nullptr;
    pInputBox = pInput;
    D2UIWidgetStrc* pChannel = (D2UIWidgetStrc*)UI_FindDescendantByName((D2Object140D33A80Strc*)this, "ChannelName");
    if (pChannel && !IsA(pChannel, sub_0000000140675C90()))
        pChannel = nullptr;
    pChannelName = pChannel;
    int nWidth = GetRectOf(pInputBox).tSize.nX;
    nInputWidth = nWidth;
    if (pChannel)
        nInputWidth = GetRectOf(pChannel).tSize.nX + nWidth;
}
