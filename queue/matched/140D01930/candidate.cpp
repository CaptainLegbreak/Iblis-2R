// Quest log panel: after the base refresh, makes the selected entry's widget the active selection, refreshes the
// panel, then sends "SelectQuest" (with the panel's 4-byte quest id) to the UI as a quest log panel message.
unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, unsigned long long);   // 0x00000001406577E0
struct SelectionGroup_14065D670;
struct SelectionWidget_14065D670;
void sub_000000014065D670(SelectionGroup_14065D670*, SelectionWidget_14065D670*, SelectionWidget_14065D670*);   // 0x000000014065D670
struct sub_00000001401F3A40_Object;
void sub_00000001406739B0(sub_00000001401F3A40_Object* pObject);   // 0x00000001406739B0

struct Message_140D01930
{
    unsigned long long target;
    unsigned long long action;
    void* data;
    bool flag;
};
struct Owner_140D01930
{
    char aUnk000[0x180];
    char tSelection[0x18];                  // 0x180
    struct Widget_140D01930* pActive;       // 0x198
};
struct UI
{
    void** table;
    char aUnk08[0xD0 - 0x08];
    Owner_140D01930* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Widget_140D01930
{
    char aUnk000[0x160];
    Widget_140D01930* pContext;             // 0x160
};
struct Entry_140D01930
{
    char aUnk000[0x550];
    Widget_140D01930* pWidget;              // 0x550
};

struct QuestLogPanel_140D01930
{
    char aUnk000[0xA68];
    Widget_140D01930* pSelected;            // 0xA68
    char aUnkA70[0xAB4 - 0xA70];
    int nQuest;                             // 0xAB4

    void Refresh();   // 0x0000000140D01790
    void SelectQuest();
};

// 0x0000000140D01930
void QuestLogPanel_140D01930::SelectQuest()
{
    sub_00000001406739B0((sub_00000001401F3A40_Object*)this);
    Entry_140D01930* pEntry = (Entry_140D01930*)pSelected;
    if (pEntry)
    {
        Widget_140D01930* pWidget = pEntry->pWidget;
        Owner_140D01930* pOwner = g_0000000141EF6910->group;
        if (pWidget)
            pWidget->pContext = (Widget_140D01930*)pEntry;
        sub_000000014065D670((SelectionGroup_14065D670*)pOwner->tSelection, (SelectionWidget_14065D670*)pWidget, (SelectionWidget_14065D670*)pEntry);
        pOwner->pActive = pWidget;
    }
    Refresh();

    auto action = sub_00000001400649B0("electQuest", 0xaf640e4c86024182ull);
    auto target = sub_00000001400649B0("uestLogPanelMessage", 0xaf640c4c86023e1cull);
    Message_140D01930 m;
    m.data = nullptr;
    m.target = target;
    m.action = action;
    m.flag = false;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), &nQuest, 4);
    if (g_0000000141EF6910)
    {
        using Dispatch = void (*)(UI*, Message_140D01930*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
