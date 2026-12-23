struct Widget;
struct PanelGroup
{
    char _unk0x00[0x190];
    Widget* selected;
};
struct UI
{
    char _unk0x00[0xD0];
    PanelGroup* group;
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_000000014066D170(void* pWidget);   // 0x000000014066D170
struct QuestPanel_140D01790;
void sub_0000000140D01790(QuestPanel_140D01790* pPanel);   // 0x0000000140D01790

// 0x0000000140D012F0
void sub_0000000140D012F0(Widget* pWidget)
{
    sub_000000014066D170(pWidget);
    if (g_0000000141EF6910->group->selected == pWidget)
    {
        sub_0000000140D01790((QuestPanel_140D01790*)pWidget);
    }
}
