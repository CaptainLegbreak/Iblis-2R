// Input handler: a left click (when this widget is the one under the cursor) or a controller action begin with action 0
// (when this widget has the controller focus) activates the widget at the click point (origin for the controller) and
// marks the UI as pending; anything else, or any input while the UI is pending, goes to the base handler.
struct Widget;
struct InputPayload { int n0; int x; int y; int n0C; int nAction; };
struct WidgetEvent { unsigned long long target, action; InputPayload* data; };
extern const char g_0000000141630E01[]; // 0x0000000141630E01
extern const char g_0000000141631E81[]; // 0x0000000141631E81
extern const char g_0000000141631E99[]; // 0x0000000141631E99
// 0x000000014005FAB0
static __declspec(noinline) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
void* sub_0000000140604180(void* pThis, unsigned long long* pMessage);  // 0x0000000140604180
struct Point_140607D00 { int x, y; };
void sub_0000000140607F00(Widget* pWidget, Point_140607D00 tPoint);   // 0x0000000140607F00
struct Focus_140607D00 { char pad[0x178]; Widget* pHovered; char pad180[0x10]; Widget* pFocused; };
struct UI {
    unsigned char reserved[184];
    bool pending;
    unsigned char reservedB9[0xD0 - 0xB9];
    Focus_140607D00* group;    // 0xD0
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8

// The panel is passed as a small reference of one member.
struct WidgetRef_140607D00
{
    Widget* pWidget;
};

// 0x0000000140607D00
void sub_0000000140607D00(WidgetRef_140607D00 panel, WidgetEvent* event)
{
    if (event->target == sub_000000014005FAB0(g_0000000141630E01, 0xaf64044c86023084ull))
    {
        UI* ui = g_0000000141E076A8;
        if (!ui || !ui->pending)
        {
            InputPayload* pData = event->data;
            Point_140607D00 tPoint;
            if (event->action == sub_000000014005FAB0(g_0000000141631E81, 0xaf64014c86022b6bull))
            {
                tPoint.x = pData->x;
                tPoint.y = pData->y;
                if (ui->group->pHovered != panel.pWidget)
                    goto Base;
            }
            else
            {
                if (event->action != sub_000000014005FAB0(g_0000000141631E99, 0xaf63fe4c86022652ull) || pData->nAction != 0
                    || ui->group->pFocused != panel.pWidget)
                    goto Base;
                tPoint = {};
            }
            sub_0000000140607F00(panel.pWidget, tPoint);
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            return;
        }
    }
Base:
    sub_0000000140604180(panel.pWidget, (unsigned long long*)event);
}
