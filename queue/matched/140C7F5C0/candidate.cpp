// Quest log panel: after the base refresh, makes the selected entry's widget the active selection, refreshes the
// panel, then sends "SelectQuest" (with the panel's 4-byte quest id) to the UI as a quest log panel message.
unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*, const void*, unsigned long long);   // 0x00000001405E7EA0
struct SelectionGroup_1405EDCB0;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0*, SelectionWidget_1405EDCB0*, SelectionWidget_1405EDCB0*);   // 0x00000001405EDCB0
struct sub_00000001401B1240_Object;
void sub_0000000140604100(sub_00000001401B1240_Object* pObject);   // 0x0000000140604100

struct Message_140C7F5C0
{
    unsigned long long target;
    unsigned long long action;
    void* data;
    bool flag;
};
struct Owner_140C7F5C0
{
    char aUnk000[0x180];
    char tSelection[0x18];                  // 0x180
    struct Widget_140C7F5C0* pActive;       // 0x198
};
struct UI
{
    void** table;
    char aUnk08[0xD0 - 0x08];
    Owner_140C7F5C0* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Widget_140C7F5C0
{
    char aUnk000[0x160];
    Widget_140C7F5C0* pContext;             // 0x160
};
struct Entry_140C7F5C0
{
    char aUnk000[0x550];
    Widget_140C7F5C0* pWidget;              // 0x550
};

struct QuestLogPanel_140C7F5C0
{
    char aUnk000[0xA68];
    Widget_140C7F5C0* pSelected;            // 0xA68
    char aUnkA70[0xAB4 - 0xA70];
    int nQuest;                             // 0xAB4

    void Refresh();   // 0x0000000140C7F420
    void SelectQuest();
};

// 0x0000000140C7F5C0
void QuestLogPanel_140C7F5C0::SelectQuest()
{
    sub_0000000140604100((sub_00000001401B1240_Object*)this);
    Entry_140C7F5C0* pEntry = (Entry_140C7F5C0*)pSelected;
    if (pEntry)
    {
        Widget_140C7F5C0* pWidget = pEntry->pWidget;
        Owner_140C7F5C0* pOwner = g_0000000141E076A8->group;
        if (pWidget)
            pWidget->pContext = (Widget_140C7F5C0*)pEntry;
        sub_00000001405EDCB0((SelectionGroup_1405EDCB0*)pOwner->tSelection, (SelectionWidget_1405EDCB0*)pWidget, (SelectionWidget_1405EDCB0*)pEntry);
        pOwner->pActive = pWidget;
    }
    Refresh();

    auto action = sub_000000014005FAB0("electQuest", 0xaf640e4c86024182ull);
    auto target = sub_000000014005FAB0("uestLogPanelMessage", 0xaf640c4c86023e1cull);
    Message_140C7F5C0 m;
    m.data = nullptr;
    m.target = target;
    m.action = action;
    m.flag = false;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), &nQuest, 4);
    if (g_0000000141E076A8)
    {
        using Dispatch = void (*)(UI*, Message_140C7F5C0*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
    }
    if (m.data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
