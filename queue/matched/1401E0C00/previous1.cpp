struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Unit { int type; int classId; int id; };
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
    unsigned char padding[664];
    Widget* container;
    unsigned char reserved[796];
    int unitId;
    int unitType;
    Unit* unit;
    unsigned char gap[88];
    unsigned char mode;
};
extern const char g_0000000141720588[]; // 0x141720588
struct D2Object140D33A80Strc;
void* sub_0000000140667550(D2Object140D33A80Strc*, const char*); // 0x140667550
WidgetType* sub_000000014021EF60(); // 0x14021EF60
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1401E0C00
void sub_00000001401E0C00(Widget* root, Unit* unit)
{
    Widget* child = static_cast<Widget*>(sub_0000000140667550(reinterpret_cast<D2Object140D33A80Strc*>(root), g_0000000141720588));
    if (!child)
        return;
    WidgetType* expected = sub_000000014021EF60();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected) {
            if (unit) {
                child->unitId = unit->id;
                child->unitType = unit->type;
            } else {
                child->unitId = -1;
                child->unitType = 6;
            }
            child->unit = unit;
            child->mode = 0;
            return;
        }
    }
}
