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

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_00000001405FD830(void* pWidget);   // 0x00000001405FD830
struct QuestPanel_140C7F420;
void sub_0000000140C7F420(QuestPanel_140C7F420* pPanel);   // 0x0000000140C7F420

// 0x0000000140C7EF70
void sub_0000000140C7EF70(Widget* pWidget)
{
    sub_00000001405FD830(pWidget);
    if (g_0000000141E076A8->group->selected == pWidget)
    {
        sub_0000000140C7F420((QuestPanel_140C7F420*)pWidget);
    }
}
