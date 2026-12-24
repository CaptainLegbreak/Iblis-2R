struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
    unsigned char pad[408];
    Widget* action;
};
struct Callback {
    const void* type;
    Widget* owner;
    __int64 a, b, c, d;
};
extern void* g_00000001416579B0[]; // 0x1416579B0
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_000000014063F640(); // 0x14063F640
// iblis: differs This caller compares the returned type pointer against each ancestor. The void caller discards it.
struct Owner_1405E82B0;
struct Erased_1405E82B0;
void sub_00000001405E82B0(Owner_1405E82B0* pOwner, Erased_1405E82B0* pNew);   // 0x00000001405E82B0

// 0x14063CB10
void sub_000000014063CB10(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, "OptionsList");
    if (child) {
        WidgetType* expected = sub_000000014063F640();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                root->action = child;
                Callback callback;
                callback.type = g_00000001416579B0;
                callback.owner = root;
                sub_00000001405E82B0((Owner_1405E82B0*)child, (Erased_1405E82B0*)&callback);
                return;
            }
        }
    }
    root->action = nullptr;
}
