// Non-original record prefix and canonical localization string view.
struct ItemRecord{char pad[0x11c];unsigned short value;};struct StringView_1401EB9D0{const char* data;unsigned long long size;};
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
int sub_0000000140183B50(char*,const char*,...); // 0x0000000140183B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// 0x0000000140213870
void sub_0000000140213870(char* output,ItemRecord* record,int bonus){int total=record->value+bonus;if(total<=0){*output=0;}else{char text[1024];StringView_1401EB9D0 view={"ItemStats1f",11};sub_0000000140183B50(text,(const char*)sub_00000001404C3C50(&view),total);sub_0000000140BC5F20(output, 1024, text);view={"newline",7};sub_0000000140BC5F20(output, 1024, (const char*)sub_00000001404C3C50(&view));}}
