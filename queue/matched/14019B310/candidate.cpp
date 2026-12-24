struct WidgetType{void*gap[2];WidgetType*parent;};
struct Widget{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Slot10();virtual WidgetType*Type();};struct UI;
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
const char* sub_000000014008FF60(int); // 0x000000014008FF60
Widget* sub_0000000140620140(UI*,const char*); // 0x0000000140620140
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x00000001405F7CC0
WidgetType* sub_0000000140198730(); // 0x0000000140198730
// iblis: differs real RAX type-token result is directly used by this RTTI chain; old void passthrough unit discards it but physical noarg entry is identical.
bool sub_000000014013BFC0(); // 0x000000014013BFC0
void sub_000000014019AF50(Widget*,int,unsigned char); // 0x000000014019AF50
// Non-original names for actual descendant RTTI chain and belt update.
// 0x000000014019B310
void sub_000000014019B310(int value){if(g_0000000141E076A8){auto root=sub_0000000140620140(g_0000000141E076A8,sub_000000014008FF60(0));if(root){auto child=UI_FindDescendantByName(root,"Belt");if(child){auto expected=sub_0000000140198730();for(auto type=child->Type();type;type=type->parent){if(type==expected){sub_000000014019AF50(child,value,sub_000000014013BFC0());return;}}}}}}
