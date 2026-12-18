// True when the panel named "BlockingPanel" exists under the UI root 0x143440170 and is visible.

struct D2PanelManagerStrc;

struct D2WidgetStrc
{
    char _unk0x00[0x51];
    bool bVisible;                                   // +0x51
};

extern D2PanelManagerStrc* g_0000000143440170;   // 0x0000000143440170
// iblis: differs D2Global143440170Strc* in other units; GetChildPanel's verified definition takes it as its panel manager
D2WidgetStrc* sub_000000014089F760_GetChildPanel(D2PanelManagerStrc* pManager, const char* szName);   // 0x000000014089F760

// 0x00000001408474F0
bool sub_00000001408474F0()
{
    if (g_0000000143440170)
    {
        D2WidgetStrc* pPanel = sub_000000014089F760_GetChildPanel(g_0000000143440170, "BlockingPanel");
        if (pPanel && pPanel->bVisible)
        {
            return true;
        }
    }

    return false;
}
