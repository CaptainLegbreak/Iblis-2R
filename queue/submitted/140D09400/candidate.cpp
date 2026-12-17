
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
// Real FNV entry step inlined from the verified recursive hash body.
inline unsigned long long Hash_140D09400(const char* text){return *text?sub_00000001400649B0(text+1,(0xCBF29CE484222325ULL^static_cast<unsigned char>(*text))*0x100000001B3ULL):0xCBF29CE484222325ULL;}
struct Widget;struct WidgetEvent{unsigned long long id,target;};
void sub_0000000140CEC680(Widget*,WidgetEvent*); // 0x0000000140CEC680
int sub_0000000140BBA570(const char*); // 0x0000000140BBA570
void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10
// 0x0000000140D09400
void sub_0000000140D09400(Widget*panel,WidgetEvent*event){if(event->id==Hash_140D09400("LootFilterModalMessage")&&event->target==Hash_140D09400("CopyToClipboard")){auto text=*reinterpret_cast<const char**>(reinterpret_cast<char*>(panel)+0x1b0);if(!sub_0000000140BBA570(text))sub_0000000140BD1C10("LootFilterExport",4,"<>",0,"Failed to copy profile code to clipboard!");}else sub_0000000140CEC680(panel,event);}
