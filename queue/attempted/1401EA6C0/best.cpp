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
void* sub_0000000140667550(D2Object140D33A80Strc*, const char*); // 0x140667550
WidgetType* sub_000000014021EF60(); // 0x14021EF60
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// Non-original semantic RTTI cast boundary; returns null when the parent chain misses.
inline Widget* AsGrid(Widget* child){if(child){auto expected=sub_000000014021EF60();for(auto type=child->type();type;type=type->parent)if(type==expected)return child;}return nullptr;}
// 0x1401EA6C0
void sub_00000001401EA6C0(Widget* self,Unit* unit){if(self->container){Widget* child=AsGrid(static_cast<Widget*>(sub_0000000140667550(reinterpret_cast<D2Object140D33A80Strc*>(self->container),"horadriccube_grid")));if(child){if(unit){child->unitId=unit->id;child->unitType=unit->type;}else{child->unitId=-1;child->unitType=6;}child->unit=unit;child->mode=3;}}}
