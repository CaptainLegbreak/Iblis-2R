struct Widget;struct WidgetEvent{unsigned long long id,target;};struct Input_140CEC8A0;struct Panel_140CC8F10;
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
bool sub_000000014013FBD0(void*,void*); // 0x000000014013FBD0
bool sub_00000001400943C0(void*); // 0x00000001400943C0
struct Panel_140CC8F10
{
    void sub_0000000140CC8F10();   // 0x0000000140CC8F10
};
void sub_0000000140CEC680(Widget*,WidgetEvent*); // 0x0000000140CEC680
void sub_0000000140CEC8A0(Input_140CEC8A0*); // 0x0000000140CEC8A0
struct ProfileHandle{void*value;void*Get()const{return value;}};inline void* CurrentProfile(Widget*self){auto handle=*reinterpret_cast<ProfileHandle**>(reinterpret_cast<char*>(self)+0x1a8);return handle->Get();}
// Non-original observed UI owner field view and actual FNV first-character seed folding.
// 0x0000000140CC5ED0
void sub_0000000140CC5ED0(Widget*self,WidgetEvent*event){if(event->id==sub_00000001400649B0("ootFilterModalMessage",0xaf64014c86022b6bull)&&event->target==sub_00000001400649B0("eleteProfile",0xaf63f94c86021dd3ull)){auto bytes=reinterpret_cast<char*>(self);auto text=bytes+0x1b8;if(sub_000000014013FBD0(CurrentProfile(self),text)&&sub_00000001400943C0(text)){auto child=*reinterpret_cast<Panel_140CC8F10**>(bytes+0x1a0);if(child)child->sub_0000000140CC8F10();}sub_0000000140CEC8A0(reinterpret_cast<Input_140CEC8A0*>(self));}else sub_0000000140CEC680(self,event);}

