struct WidgetType{void*gap[2];WidgetType*parent;};
struct Widget{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Slot10();virtual WidgetType*Type();};struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
const char* sub_00000001400A0720(int); // 0x00000001400A0720
Widget* sub_000000014068FC60(UI*,const char*); // 0x000000014068FC60
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
WidgetType* sub_00000001401DB1A0(); // 0x00000001401DB1A0
// iblis: differs real RAX type-token result is directly used by this RTTI chain; old void passthrough unit discards it but physical noarg entry is identical.
bool sub_000000014016A2B0(); // 0x000000014016A2B0
void sub_00000001401DD9A0(Widget*,int,unsigned char); // 0x00000001401DD9A0
// Non-original names for actual descendant RTTI chain and belt update.
// 0x00000001401DDD50
void sub_00000001401DDD50(int value){if(g_0000000141EF6910){auto root=sub_000000014068FC60(g_0000000141EF6910,sub_00000001400A0720(0));if(root){auto child=UI_FindDescendantByName(root,"Belt");if(child){auto expected=sub_00000001401DB1A0();for(auto type=child->Type();type;type=type->parent){if(type==expected){sub_00000001401DD9A0(child,value,sub_000000014016A2B0());return;}}}}}}
