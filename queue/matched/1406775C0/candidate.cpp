// Input handler: a left click (when this widget is the one under the cursor) or a controller action begin with action 0
// (when this widget has the controller focus) activates the widget at the click point (origin for the controller) and
// marks the UI as pending; anything else, or any input while the UI is pending, goes to the base handler.
struct Widget;
struct InputPayload { int n0; int x; int y; int n0C; int nAction; };
struct WidgetEvent { unsigned long long target, action; InputPayload* data; };
extern const char g_000000014171CE51[]; // 0x000000014171CE51
extern const char g_000000014171DF71[]; // 0x000000014171DF71
extern const char g_000000014171DF89[]; // 0x000000014171DF89
// 0x00000001400649B0
static __declspec(noinline) unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
void* sub_0000000140673A30(void* pThis, unsigned long long* pMessage);  // 0x0000000140673A30
struct Point_1406775C0 { int x, y; };
void sub_00000001406777C0(Widget* pWidget, Point_1406775C0 tPoint);   // 0x00000001406777C0
struct Focus_1406775C0 { char pad[0x178]; Widget* pHovered; char pad180[0x10]; Widget* pFocused; };
struct UI {
    unsigned char reserved[184];
    bool pending;
    unsigned char reservedB9[0xD0 - 0xB9];
    Focus_1406775C0* group;    // 0xD0
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910

// The panel is passed as a small reference of one member.
struct WidgetRef_1406775C0
{
    Widget* pWidget;
};

// 0x00000001406775C0
void sub_00000001406775C0(WidgetRef_1406775C0 panel, WidgetEvent* event)
{
    if (event->target == sub_00000001400649B0(g_000000014171CE51, 0xaf64044c86023084ull))
    {
        UI* ui = g_0000000141EF6910;
        if (!ui || !ui->pending)
        {
            InputPayload* pData = event->data;
            Point_1406775C0 tPoint;
            if (event->action == sub_00000001400649B0(g_000000014171DF71, 0xaf64014c86022b6bull))
            {
                tPoint.x = pData->x;
                tPoint.y = pData->y;
                if (ui->group->pHovered != panel.pWidget)
                    goto Base;
            }
            else
            {
                if (event->action != sub_00000001400649B0(g_000000014171DF89, 0xaf63fe4c86022652ull) || pData->nAction != 0
                    || ui->group->pFocused != panel.pWidget)
                    goto Base;
                tPoint = {};
            }
            sub_00000001406777C0(panel.pWidget, tPoint);
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            return;
        }
    }
Base:
    sub_0000000140673A30(panel.pWidget, (unsigned long long*)event);
}
