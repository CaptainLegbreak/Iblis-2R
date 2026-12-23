extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

// A message to a manager of the interface. A button's callback is one too, kept until the button is pressed.
struct MessageOptions_140D4BA40
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    __forceinline void Free()
    {
        if (pBuffer)
            ((Heap*)g_0000000141A87F18)->free(pBuffer);
    }
    __forceinline void MoveFrom(MessageOptions_140D4BA40& tOther)
    {
        nManager = tOther.nManager;
        nEvent = tOther.nEvent;
        void* const pNew = tOther.pBuffer;
        tOther.pBuffer = nullptr;
        void* const pOld = pBuffer;
        pBuffer = pNew;
        if (pOld)
            ((Heap*)g_0000000141A87F18)->free(pOld);
        bFlag = tOther.bFlag;
    }
};
struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;                     // 0x10
};
struct Widget;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_0000000140692950();   // 0x0000000140692950
EnumType_000000014014D5A0* sub_00000001406752B0();   // 0x00000001406752B0
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90
EnumType_000000014014D5A0* sub_000000014066C0A0();   // 0x000000014066C0A0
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
struct ConfirmationModal_140656520 : Widget
{
    char unk0x58[0x169 - 0x58];
    bool bDismissable;                      // 0x169
};
struct DismissableModal_140656520 : Widget
{
    char unk0x58[0x180 - 0x58];
    MessageOptions_140D4BA40 tOnDismiss;    // 0x180
};
struct TextBox_140656520 : Widget
{
    char unk0x58[0x88 - 0x58];
    String_140035890 tText;                 // 0x88
};
struct Button_140656520 : Widget
{
    char unk0x58[0x718 - 0x58];
    char tLabelBox[0x88];                   // 0x718
    String_140035890 tLabel;                // 0x7A0
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(MessageOptions_140D4BA40* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

static __forceinline bool IsA(Widget* pWidget, const void* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
template<class T> static __forceinline T* Cast(Widget* pWidget, EnumType_000000014014D5A0* (*pfnType)())
{
    return pWidget && IsA(pWidget, pfnType()) ? static_cast<T*>(pWidget) : nullptr;
}
template<class T> static __forceinline T* FindPanel(const char* szName, EnumType_000000014014D5A0* (*pfnType)())
{
    if (g_0000000141EF6910)
    {
        Widget* const pWidget = sub_000000014068FC60(g_0000000141EF6910, szName);
        if (pWidget && IsA(pWidget, pfnType()))
            return static_cast<T*>(pWidget);
    }
    return nullptr;
}
static __forceinline void Send(MessageOptions_140D4BA40& tMessage)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(&tMessage);
    tMessage.Free();
}
template<unsigned long long N> static __forceinline void SendToPanels(const char* szAction, unsigned long long nHash, const char (&szPanel)[N])
{
    auto nAction = sub_00000001400649B0(szAction, nHash);
    auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    MessageOptions_140D4BA40 tMessage;
    tMessage.pBuffer = nullptr;
    tMessage.bFlag = true;
    tMessage.nManager = nTarget;
    tMessage.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessage), szPanel, N);
    tMessage.bFlag = true;
    Send(tMessage);
}
template<unsigned long long N> static __forceinline void ClosePanel(const char (&szPanel)[N]) { SendToPanels("losePanel", 0xaf63fe4c86022652ull, szPanel); }
static __forceinline void SetText(String_140035890& tText, const char* pszText)
{
    sub_0000000140069E00(&tText, pszText, Param2_140069E00{ *pszText ? strlen(pszText) : 0 });
}

// Shows a message box with one button. A confirmation that can be dismissed and an older message box are closed first;
// the callback for the button is taken over from the caller.
// 0x0000000140656520
void sub_0000000140656520(const char* pszText, void* pButton, MessageOptions_140D4BA40* pOptions)
{
    MessageOptions_140D4BA40 tCloseConfirmation;
    MessageOptions_140D4BA40 tCloseOld;
    MessageOptions_140D4BA40 tOpen;
    ConfirmationModal_140656520* pConfirmation = FindPanel<ConfirmationModal_140656520>("ConfirmationModal", sub_0000000140692950);
    if (pConfirmation && pConfirmation->visible && pConfirmation->bDismissable)
    {
        auto nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        tCloseConfirmation.pBuffer = nullptr;
        tCloseConfirmation.bFlag = true;
        tCloseConfirmation.nManager = nTarget;
        tCloseConfirmation.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tCloseConfirmation), "ConfirmationModal", sizeof("ConfirmationModal"));
        tCloseConfirmation.bFlag = true;
        Send(tCloseConfirmation);
    }
    DismissableModal_140656520* pOld = FindPanel<DismissableModal_140656520>("DismissableModal", sub_00000001406752B0);
    if (pOld && pOld->visible)
    {
        auto nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        tCloseOld.pBuffer = nullptr;
        tCloseOld.bFlag = true;
        tCloseOld.nManager = nTarget;
        tCloseOld.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tCloseOld), "DismissableModal", sizeof("DismissableModal"));
        tCloseOld.bFlag = true;
        Send(tCloseOld);
    }
    {
        auto nAction = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
        auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        tOpen.pBuffer = nullptr;
        tOpen.bFlag = true;
        tOpen.nManager = nTarget;
        tOpen.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tOpen), "DismissableModal", sizeof("DismissableModal"));
        tOpen.bFlag = true;
        Send(tOpen);
    }
    DismissableModal_140656520* pModal = FindPanel<DismissableModal_140656520>("DismissableModal", sub_00000001406752B0);
    if (pModal)
    {
        pModal->tOnDismiss.MoveFrom(*pOptions);
        TextBox_140656520* pPrompt = Cast<TextBox_140656520>(UI_FindDescendantByName(pModal, "Prompt"), sub_0000000140675C90);
        if (pPrompt)
        {
            SetText(pPrompt->tText, pszText);
            reinterpret_cast<Panel_1406770C0*>(pPrompt)->sub_00000001406770C0();
        }
        Button_140656520* pDismiss = Cast<Button_140656520>(UI_FindDescendantByName(pModal, "Dismiss"), sub_000000014066C0A0);
        if (pDismiss)
        {
            SetText(pDismiss->tLabel, static_cast<const char*>(pButton));
            reinterpret_cast<Panel_1406770C0*>(pDismiss->tLabelBox)->sub_00000001406770C0();
        }
    }
}
