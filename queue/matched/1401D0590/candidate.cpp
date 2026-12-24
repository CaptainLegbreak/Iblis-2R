struct StringView_1401A9400{const char* data;unsigned long long size;};
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
int sub_000000014014F1F0(char*,const char*,...); // 0x000000014014F1F0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
// 0x00000001401D0590
void sub_00000001401D0590(char* output,int value){StringView_1401A9400 view{"ItemStats1p",11};char buffer[1024];sub_000000014014F1F0(buffer,(const char*)sub_0000000140477D70(&view),value);sub_0000000140B4BB80(output, 1024, buffer);view={"newline",7};sub_0000000140B4BB80(output, 1024, (const char*)sub_0000000140477D70(&view));}
