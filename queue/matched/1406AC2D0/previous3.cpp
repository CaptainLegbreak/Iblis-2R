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
extern const char g_000000014173CE40[]; // 0x14173CE40
extern void* g_0000000141744580[]; // 0x141744580
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_00000001406AEE40(); // 0x1406AEE40
// iblis: differs This caller compares the returned type pointer against each ancestor. The void caller discards it.
struct Owner_140657BF0;
struct Erased_140657BF0;
void sub_0000000140657BF0(Owner_140657BF0* pOwner, Erased_140657BF0* pNew);   // 0x0000000140657BF0

// 0x1406AC2D0
void sub_00000001406AC2D0(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, g_000000014173CE40);
    if (child) {
        WidgetType* expected = sub_00000001406AEE40();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                root->action = child;
                Callback callback;
                callback.type = g_0000000141744580;
                callback.owner = root;
                sub_0000000140657BF0((Owner_140657BF0*)child, (Erased_140657BF0*)&callback);
                return;
            }
        }
    }
    root->action = nullptr;
}
