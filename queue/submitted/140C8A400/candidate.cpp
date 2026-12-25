struct Widget;
struct PanelGroup
{
    char unk0x000[0x188];
    Widget* pFocus;                         // 0x188
};
struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0x0B8
    char unk0xB9[0xD0 - 0xB9];
    PanelGroup* group;                      // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct EventData_140C8A400
{
    char pad00[0x10];
    int nKey;                               // 0x10
};
struct WidgetEvent
{
    unsigned long long id;                  // 0x00
    unsigned long long nId;               // 0x08
    EventData_140C8A400* pData;              // 0x10
};
struct Panel_140C8A400
{
    char pad000[0x178];
    void* pTabs;                            // 0x178
};
extern const char g_0000000141655369[];   // 0x0000000141655369
extern const char g_0000000141630E01[];   // 0x0000000141630E01
extern const char g_0000000141631E99[];   // 0x0000000141631E99
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
bool sub_0000000140C8A500(Widget* panel, WidgetEvent* event);   // 0x0000000140C8A500
void sub_00000001406420D0(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406420D0
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0

inline bool OnInput_140C8A400(Widget* panel, WidgetEvent* event)
{
    bool bDone = false;
    if (event->nId == sub_000000014005FAB0(g_0000000141631E99, 0xaf63fe4c86022652ull) && g_0000000141E076A8->group->pFocus == panel && event->pData->nKey == 0x16)
    {
        void* pTabs = reinterpret_cast<Panel_140C8A400*>(panel)->pTabs;
        if (pTabs)
        {
            sub_00000001406420D0(pTabs, 1, nullptr, reinterpret_cast<void*>(2));
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            bDone = true;
        }
    }
    return bDone;
}

// Handles the panel's own messages and the key that opens the next tab; the rest goes to the widget.
// 0x0000000140C8A400
void sub_0000000140C8A400(Widget* panel, WidgetEvent* event)
{
    bool bDone = false;
    const unsigned long long nFilter = sub_000000014005FAB0(g_0000000141655369, 0xaf64014c86022b6bull);
    const unsigned long long nId = event->id;
    if (nId == nFilter)
        bDone = sub_0000000140C8A500(panel, event);
    else if (nId == sub_000000014005FAB0(g_0000000141630E01, 0xaf64044c86023084ull))
        bDone = OnInput_140C8A400(panel, event);
    if (!bDone)
        sub_00000001405F7FA0(panel, event);
}
