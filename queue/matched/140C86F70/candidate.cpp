
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
// Real FNV entry step inlined from the verified recursive hash body.
inline unsigned long long Hash_140C86F70(const char* text){return *text?sub_000000014005FAB0(text+1,(0xCBF29CE484222325ULL^static_cast<unsigned char>(*text))*0x100000001B3ULL):0xCBF29CE484222325ULL;}
struct Widget;struct WidgetEvent{unsigned long long id,target;};
void sub_0000000140C6BB70(Widget*,WidgetEvent*); // 0x0000000140C6BB70
int sub_0000000140B40520(const char*); // 0x0000000140B40520
void sub_0000000140B57020(const char*,int,const char*,int,const char*,...); // 0x0000000140B57020
// 0x0000000140C86F70
void sub_0000000140C86F70(Widget*panel,WidgetEvent*event){if(event->id==Hash_140C86F70("LootFilterModalMessage")&&event->target==Hash_140C86F70("CopyToClipboard")){auto text=*reinterpret_cast<const char**>(reinterpret_cast<char*>(panel)+0x1b0);if(!sub_0000000140B40520(text))sub_0000000140B57020("LootFilterExport",4,"<>",0,"Failed to copy profile code to clipboard!");}else sub_0000000140C6BB70(panel,event);}
