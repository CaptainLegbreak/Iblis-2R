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
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001401DB810(); // 0x1401DB810
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// Shows the unit in both trade grids: "grid_them" in mode 1, "grid_us" in mode 2.
// 0x00000001401EF6A0
void sub_00000001401EF6A0(Widget* root_p, Unit* unit)
{
    // non-original: read through a reference, which gives the original's register order
    Widget*& root_r = root_p;
    Widget* root = root_r;
    Widget* child = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)(reinterpret_cast<D2Object140CB0CD0Strc*>(root)), "grid_them")));
    if (child) {
        WidgetType* expected = sub_00000001401DB810();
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
    child = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)(reinterpret_cast<D2Object140CB0CD0Strc*>(root)), "grid_us")));
    if (!child)
        return;
    WidgetType* expected = sub_00000001401DB810();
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
