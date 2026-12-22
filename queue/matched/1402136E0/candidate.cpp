struct StringView_1401EB9D0{const char* data;unsigned long long size;};
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
int sub_0000000140183B50(char*,const char*,...); // 0x0000000140183B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// 0x00000001402136E0
void sub_00000001402136E0(char* output,int value){StringView_1401EB9D0 view{"ItemStats1p",11};char buffer[1024];sub_0000000140183B50(buffer,(const char*)sub_00000001404C3C50(&view),value);sub_0000000140BC5F20(output, 1024, buffer);view={"newline",7};sub_0000000140BC5F20(output, 1024, (const char*)sub_00000001404C3C50(&view));}
