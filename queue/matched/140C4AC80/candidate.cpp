struct Widget;struct WidgetEvent{unsigned long long id,target;};struct Input_140C6BD90;struct Panel_140C4DD00;
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
bool sub_000000014011A790(void*,void*); // 0x000000014011A790
bool sub_00000001400837C0(void*); // 0x00000001400837C0
struct Panel_140C4DD00
{
    void sub_0000000140C4DD00();   // 0x0000000140C4DD00
};
void sub_0000000140C6BB70(Widget*,WidgetEvent*); // 0x0000000140C6BB70
void sub_0000000140C6BD90(Input_140C6BD90*); // 0x0000000140C6BD90
struct ProfileHandle{void*value;void*Get()const{return value;}};inline void* CurrentProfile(Widget*self){auto handle=*reinterpret_cast<ProfileHandle**>(reinterpret_cast<char*>(self)+0x1a8);return handle->Get();}
// Non-original observed UI owner field view and actual FNV first-character seed folding.
// 0x0000000140C4AC80
void sub_0000000140C4AC80(Widget*self,WidgetEvent*event){if(event->id==sub_000000014005FAB0("ootFilterModalMessage",0xaf64014c86022b6bull)&&event->target==sub_000000014005FAB0("eleteProfile",0xaf63f94c86021dd3ull)){auto bytes=reinterpret_cast<char*>(self);auto text=bytes+0x1b8;if(sub_000000014011A790(CurrentProfile(self),text)&&sub_00000001400837C0(text)){auto child=*reinterpret_cast<Panel_140C4DD00**>(bytes+0x1a0);if(child)child->sub_0000000140C4DD00();}sub_0000000140C6BD90(reinterpret_cast<Input_140C6BD90*>(self));}else sub_0000000140C6BB70(self,event);}

