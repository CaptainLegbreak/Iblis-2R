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
extern UI* g_0000000141EF6910; // 0x141EF6910
struct Link { unsigned char pad[1360]; Widget* target; };
struct sub_00000001401F3A40_Object {
    unsigned char pad[2664];
    Link* handle;
};
void sub_00000001406739B0(sub_00000001401F3A40_Object*); // 0x1406739B0
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p,SelectionWidget_14065D670* active,SelectionWidget_14065D670* related);   // 0x000000014065D670

// 0x14066D490
void sub_000000014066D490(sub_00000001401F3A40_Object* panel)
{
    sub_00000001406739B0(panel);
    Link* handle = panel->handle;
    if (!handle)
        return;
    FocusState* group = g_0000000141EF6910->group;
    Widget* widget = handle->target;
    if (widget)
        widget->handle = handle;
    sub_000000014065D670(&group->registry, (SelectionWidget_14065D670*)widget, (SelectionWidget_14065D670*)handle);
    group->current = widget;
}
