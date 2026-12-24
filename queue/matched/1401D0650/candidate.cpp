// Non-original record prefix and canonical localization string view.
struct ItemRecord{char pad[0x11a];unsigned short value;};struct StringView_1401A9400{const char* data;unsigned long long size;};
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
int sub_000000014014F1F0(char*,const char*,...); // 0x000000014014F1F0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
// 0x00000001401D0650
void sub_00000001401D0650(char* output,ItemRecord* record,int bonus){int total=record->value+bonus;if(total<=0){*output=0;}else{char text[1024];StringView_1401A9400 view={"ItemStats1e",11};sub_000000014014F1F0(text,(const char*)sub_0000000140477D70(&view),total);sub_0000000140B4BB80(output, 1024, text);view={"newline",7};sub_0000000140B4BB80(output, 1024, (const char*)sub_0000000140477D70(&view));}}
