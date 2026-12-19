struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001406B29F0(); // 0x00000001406B29F0
// Non-original demonstrated UI-manager, widget and runtime-type prefixes.
struct Owner_67FF80;
struct Type_67FF80{char pad0[16];Type_67FF80* base;};
struct Widget_67FF80{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Set(bool);virtual Type_67FF80* GetType();char pad8[0x49];bool state;char pad52[0x546];Owner_67FF80* owner;};
struct Manager_67FF80{char pad0[0x190];Widget_67FF80* active;};
struct UI_67FF80{char pad0[0xd0];Manager_67FF80* manager;};
struct Owner_67FF80{char pad0[0x101];bool special;char pad102[14];bool enabled;char pad111[0x2f];Widget_67FF80* widget;int index;};
inline bool IsType_67FF80(Widget_67FF80* w,EnumType_000000014014D5A0* wanted){Type_67FF80* type=w->GetType();while(type){if(type==(Type_67FF80*)wanted)return true;type=type->base;}return false;}
// Updates the widget flag, suppressing it for an active owned controller of the observed type.
// 0x000000014067FF80
void sub_000000014067FF80(Owner_67FF80* owner){if(owner->widget){bool enabled=false;if(owner->enabled){enabled=owner->index!=-1;if(g_0000000141EBE4B7&&owner->special){Widget_67FF80* active=((UI_67FF80*)g_0000000141EF6910)->manager->active;if(active&&IsType_67FF80(active,sub_00000001406B29F0())){if(active->owner==owner)enabled=false;}}}if(owner->widget->state!=enabled)owner->widget->Set(enabled);}}
