unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

struct UI_140679A70
{
    char a00[0xB8];
    bool bConsumed;                     // 0xB8
};
extern UI_140679A70* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Action_140679A70
{
    char a00[0x10];
    int nButton;                        // 0x10
};

struct Message_140679A70
{
    unsigned long long nTarget;         // 0x00
    unsigned long long nAction;         // 0x08
    Action_140679A70* pData;            // 0x10
};

struct Panel_140679A70
{
    char a000[0xA38];
    bool bToggled;                      // 0xA38
    bool bToggleable;                   // 0xA39

    void OnMessage(Message_140679A70* pMessage);
};

// Toggles the panel on a right click (or, with a controller, on its button 7) when it is toggleable and the
// input is not consumed yet; every other message goes to the base widget.
// 0x0000000140679A70
void Panel_140679A70::OnMessage(Message_140679A70* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xAF64044C86023084ull) && bToggleable)
    {
        const unsigned long long nRightClick = sub_00000001400649B0("ightMouseButtonDown", 0xAF640F4C86024335ull);
        UI_140679A70* pUI = g_0000000141EF6910;
        if (pMessage->nAction == nRightClick
            || (g_0000000141EBE4B7 && pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xAF63FE4C86022652ull)
                && !(pUI && pUI->bConsumed) && pMessage->pData->nButton == 7))
        {
            bToggled = !bToggled;
            if (pUI)
                pUI->bConsumed = true;
            return;
        }
    }
    sub_00000001406678E0(reinterpret_cast<Widget*>(this), pMessage);
}
