struct Widget;
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_000000014066E1E0(); // 0x000000014066E1E0
// Non-original demonstrated virtual/type/owner prefixes.
struct Type_689120{char pad[16];Type_689120* base;};
struct Widget_689120{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Slot10();virtual Type_689120* GetType();virtual void Slot12();virtual float Measure(bool);char pad8[0x28];Widget_689120* parent;};
struct MeasureTable_689120{void* slots[13];float(*Measure)(Widget_689120*,bool);};
struct Owner_689120{char pad0[0x30];Widget_689120* parent;char pad38[0x590];bool mode;char pad5C9[3];float measured;char pad5D0[8];const char* name;char pad5E0[32];Widget_689120* cached;};
inline bool IsPanel_689120(Widget_689120* w,EnumType_000000014014D5A0* wanted){Type_689120* type=w->GetType();while(type){if(type==(Type_689120*)wanted)return true;type=type->base;}return false;}
// Lazily binds the named widget below a panel ancestor and caches its measurement.
// 0x0000000140689120
Widget_689120* sub_0000000140689120(Owner_689120* owner){if(!owner->cached){Widget_689120* parent=owner->parent;for(;;){if(parent&&IsPanel_689120(parent,sub_000000014066E1E0()))break;parent=parent->parent;}Widget_689120* child=(Widget_689120*)UI_FindDescendantByName((Widget*)parent,owner->name);if(child){owner->cached=child;auto table=*(MeasureTable_689120**)child;auto fn=table->Measure;owner->measured=fn(child,owner->mode);*(Owner_689120**)((char*)owner->cached+0xc0)=owner;}}return owner->cached;}

