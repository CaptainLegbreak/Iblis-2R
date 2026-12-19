struct Widget;
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_000000014066E1E0(); // 0x000000014066E1E0
EnumType_000000014014D5A0* sub_0000000140688240(); // 0x0000000140688240
// Non-original observed runtime-type and widget virtual prefixes; canonical Widget remains opaque.
struct Type_6B2930{char pad[16];Type_6B2930* base;};
struct Widget_6B2930{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Slot10();virtual Type_6B2930* GetType();char pad8[0x28];Widget_6B2930* parent;};
struct Owner_6B2930{char pad0[0x30];Widget_6B2930* widget;char pad38[0x60];const char* name;char padA0[0x20];Widget_6B2930* selected;};
inline bool IsType_6B2930(Widget_6B2930* w,EnumType_000000014014D5A0* wanted){Type_6B2930* type=w->GetType();while(type){if(type==(Type_6B2930*)wanted)return true;type=type->base;}return false;}
// Finds a panel ancestor, then binds a named scroll controller to its owner.
// 0x00000001406B2930
void sub_00000001406B2930(Owner_6B2930* owner){Widget_6B2930* panel=owner->widget;for(;;){if(panel&&IsType_6B2930(panel,sub_000000014066E1E0()))break;panel=panel->parent;}Widget_6B2930* child=(Widget_6B2930*)UI_FindDescendantByName((Widget*)panel,owner->name);if(child&&IsType_6B2930(child,sub_0000000140688240())){owner->selected=child;*(Owner_6B2930**)((char*)child+0x600)=owner;}}
