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
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014021EF60(); // 0x14021EF60
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

extern const char g_0000000141722DD0[];   // 0x0000000141722DD0
extern const char g_0000000141722DC8[];   // 0x0000000141722DC8

// Shows the unit in both trade grids: "grid_them" in mode 1, "grid_us" in mode 2.
// 0x0000000140233CD0
void sub_0000000140233CD0(Widget* root_p, Unit* unit)
{
    // non-original: read through a reference, which gives the original's register order
    Widget*& root_r = root_p;
    Widget* root = root_r;
    Widget* child = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(root)), g_0000000141722DD0)));
    if (child) {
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
                child->mode = 1;
                break;
            }
        }
    }
    child = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(root)), g_0000000141722DC8)));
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
            child->mode = 2;
            return;
        }
    }
}
