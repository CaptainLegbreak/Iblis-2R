unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Widget;
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0

struct UI_14060A0D0
{
    char a00[0xB8];
    bool bConsumed;                     // 0xB8
};
extern UI_14060A0D0* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Action_14060A0D0
{
    char a00[0x10];
    int nButton;                        // 0x10
};

struct Message_14060A0D0
{
    unsigned long long nTarget;         // 0x00
    unsigned long long nAction;         // 0x08
    Action_14060A0D0* pData;            // 0x10
};

struct Panel_14060A0D0
{
    char a000[0xA38];
    bool bToggled;                      // 0xA38
    bool bToggleable;                   // 0xA39

    void OnMessage(Message_14060A0D0* pMessage);
};

// Toggles the panel on a right click (or, with a controller, on its button 7) when it is toggleable and the
// input is not consumed yet; every other message goes to the base widget.
// 0x000000014060A0D0
void Panel_14060A0D0::OnMessage(Message_14060A0D0* pMessage)
{
    if (pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xAF64044C86023084ull) && bToggleable)
    {
        const unsigned long long nRightClick = sub_000000014005FAB0("ightMouseButtonDown", 0xAF640F4C86024335ull);
        UI_14060A0D0* pUI = g_0000000141E076A8;
        if (pMessage->nAction == nRightClick
            || (g_0000000141DCF25F && pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xAF63FE4C86022652ull)
                && !(pUI && pUI->bConsumed) && pMessage->pData->nButton == 7))
        {
            bToggled = !bToggled;
            if (pUI)
                pUI->bConsumed = true;
            return;
        }
    }
    sub_00000001405F7FA0(reinterpret_cast<Widget*>(this), pMessage);
}
