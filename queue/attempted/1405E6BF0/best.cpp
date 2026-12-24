extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

// A message to a manager of the interface. A button's callback is one too, kept until the button is pressed.
struct MessageOptions_140CC7CC0
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    __forceinline void Free()
    {
        if (pBuffer)
            ((Heap*)g_0000000141998D18)->free(pBuffer);
    }
    __forceinline void MoveFrom(MessageOptions_140CC7CC0& tOther)
    {
        nManager = tOther.nManager;
        nEvent = tOther.nEvent;
        void* const pNew = tOther.pBuffer;
        tOther.pBuffer = nullptr;
        void* const pOld = pBuffer;
        pBuffer = pNew;
        if (pOld)
            ((Heap*)g_0000000141998D18)->free(pOld);
        bFlag = tOther.bFlag;
    }
};
struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;                     // 0x10
};
struct Widget;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140622DC0();   // 0x0000000140622DC0
EnumType_0000000140122310* sub_0000000140605A00();   // 0x0000000140605A00
EnumType_0000000140122310* sub_00000001406063D0();   // 0x00000001406063D0
EnumType_0000000140122310* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs the button type's getter; the verified view gives it no result
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual WidgetType* GetType();          // +0x58

    char unk0x08[0x51 - 0x08];
    bool visible;                           // 0x51
};
struct ConfirmationModal_1405E6BF0 : Widget
{
    char unk0x58[0x169 - 0x58];
    bool bDismissable;                      // 0x169
};
struct DismissableModal_1405E6BF0 : Widget
{
    char unk0x58[0x180 - 0x58];
    MessageOptions_140CC7CC0 tOnDismiss;    // 0x180
};
struct TextBox_1405E6BF0 : Widget
{
    char unk0x58[0x88 - 0x58];
    String_1400357E0 tText;                 // 0x88
};
struct Button_1405E6BF0 : Widget
{
    char unk0x58[0x718 - 0x58];
    char tLabelBox[0x88];                   // 0x718
    String_1400357E0 tLabel;                // 0x7A0
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(MessageOptions_140CC7CC0* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

static __forceinline bool IsA(Widget* pWidget, const void* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
template<class T> static __forceinline T* Cast(Widget* pWidget, EnumType_0000000140122310* (*pfnType)())
{
    return pWidget && IsA(pWidget, pfnType()) ? static_cast<T*>(pWidget) : nullptr;
}
template<class T> static __forceinline T* FindPanel(const char* szName, EnumType_0000000140122310* (*pfnType)())
{
    if (g_0000000141E076A8)
    {
        Widget* const pWidget = sub_0000000140620140(g_0000000141E076A8, szName);
        if (pWidget && IsA(pWidget, pfnType()))
            return static_cast<T*>(pWidget);
    }
    return nullptr;
}
static __forceinline void Send(MessageOptions_140CC7CC0& tMessage)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(&tMessage);
    tMessage.Free();
}
template<unsigned long long N> static __forceinline void SendToPanels(const char* szAction, unsigned long long nHash, const char (&szPanel)[N])
{
    auto nAction = sub_000000014005FAB0(szAction, nHash);
    auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    MessageOptions_140CC7CC0 tMessage;
    tMessage.pBuffer = nullptr;
    tMessage.bFlag = true;
    tMessage.nManager = nTarget;
    tMessage.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), szPanel, N);
    tMessage.bFlag = true;
    Send(tMessage);
}
template<unsigned long long N> static __forceinline void ClosePanel(const char (&szPanel)[N]) { SendToPanels("losePanel", 0xaf63fe4c86022652ull, szPanel); }
static __forceinline void SetText(String_1400357E0& tText, const char* pszText)
{
    sub_00000001400648B0(&tText, pszText, Param2_1400648B0{ *pszText ? strlen(pszText) : 0 });
}

// Shows a message box with one button. A confirmation that can be dismissed and an older message box are closed first;
// the callback for the button is taken over from the caller.
// 0x00000001405E6BF0
void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions)
{
    MessageOptions_140CC7CC0 tCloseConfirmation;
    MessageOptions_140CC7CC0 tCloseOld;
    MessageOptions_140CC7CC0 tOpen;
    ConfirmationModal_1405E6BF0* pConfirmation = FindPanel<ConfirmationModal_1405E6BF0>("ConfirmationModal", sub_0000000140622DC0);
    if (pConfirmation && pConfirmation->visible && pConfirmation->bDismissable)
    {
        auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        tCloseConfirmation.pBuffer = nullptr;
        tCloseConfirmation.bFlag = true;
        tCloseConfirmation.nManager = nTarget;
        tCloseConfirmation.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tCloseConfirmation), "ConfirmationModal", sizeof("ConfirmationModal"));
        tCloseConfirmation.bFlag = true;
        Send(tCloseConfirmation);
    }
    DismissableModal_1405E6BF0* pOld = FindPanel<DismissableModal_1405E6BF0>("DismissableModal", sub_0000000140605A00);
    if (pOld && pOld->visible)
    {
        auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        tCloseOld.pBuffer = nullptr;
        tCloseOld.bFlag = true;
        tCloseOld.nManager = nTarget;
        tCloseOld.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tCloseOld), "DismissableModal", sizeof("DismissableModal"));
        tCloseOld.bFlag = true;
        Send(tCloseOld);
    }
    {
        auto nAction = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
        auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        tOpen.pBuffer = nullptr;
        tOpen.bFlag = true;
        tOpen.nManager = nTarget;
        tOpen.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tOpen), "DismissableModal", sizeof("DismissableModal"));
        tOpen.bFlag = true;
        Send(tOpen);
    }
    DismissableModal_1405E6BF0* pModal = FindPanel<DismissableModal_1405E6BF0>("DismissableModal", sub_0000000140605A00);
    if (pModal)
    {
        pModal->tOnDismiss.MoveFrom(*pOptions);
        TextBox_1405E6BF0* pPrompt = Cast<TextBox_1405E6BF0>(UI_FindDescendantByName(pModal, "Prompt"), sub_00000001406063D0);
        if (pPrompt)
        {
            SetText(pPrompt->tText, pszText);
            reinterpret_cast<Panel_140607800*>(pPrompt)->sub_0000000140607800();
        }
        Button_1405E6BF0* pDismiss = Cast<Button_1405E6BF0>(UI_FindDescendantByName(pModal, "Dismiss"), sub_00000001405FC760);
        if (pDismiss)
        {
            SetText(pDismiss->tLabel, static_cast<const char*>(pButton));
            reinterpret_cast<Panel_140607800*>(pDismiss->tLabelBox)->sub_0000000140607800();
        }
    }
}
