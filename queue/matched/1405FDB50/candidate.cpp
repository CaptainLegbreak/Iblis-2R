struct Widget {
    unsigned char pad[352];
    void* handle;
};
struct Registry { unsigned char pad[24]; };
struct FocusState {
    unsigned char pad[384];
    Registry registry;
    Widget* current;
};
struct UI {
    unsigned char pad[208];
    FocusState* group;
};
extern UI* g_0000000141E076A8; // 0x141E076A8
struct Link { unsigned char pad[1360]; Widget* target; };
struct sub_00000001401B1240_Object {
    unsigned char pad[2664];
    Link* handle;
};
void sub_0000000140604100(sub_00000001401B1240_Object*); // 0x140604100
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p,SelectionWidget_1405EDCB0* active,SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0

// 0x1405FDB50
void sub_00000001405FDB50(sub_00000001401B1240_Object* panel)
{
    sub_0000000140604100(panel);
    Link* handle = panel->handle;
    if (!handle)
        return;
    FocusState* group = g_0000000141E076A8->group;
    Widget* widget = handle->target;
    if (widget)
        widget->handle = handle;
    sub_00000001405EDCB0(&group->registry, (SelectionWidget_1405EDCB0*)widget, (SelectionWidget_1405EDCB0*)handle);
    group->current = widget;
}
