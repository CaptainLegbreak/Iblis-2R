// Non-original two-field localization string-view model.
struct StringView_1401EB9D0{const char* data;unsigned long long size;};
extern void* g_00000001419F0968; // 0x00000001419F0968
int sub_0000000140212F60(char*,const char*,...); // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// Non-original const-char view adapts the canonical opaque localization return to the append input.
// 0x0000000140204430
void sub_0000000140204430(char* output,unsigned short prefix,unsigned short suffix,int value,bool sign){if(!value)return;char number[32];const char* format;if(sign&&value>=0)format="+%d";else format="%d";sub_0000000140212F60(number,format,value);sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(prefix, g_00000001419F0968)));sub_0000000140BC5F20(output, 2048, number);sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(suffix, g_00000001419F0968)));StringView_1401EB9D0 newline={"newline",7};sub_0000000140BC5F20(output, 2048, (const char*)sub_00000001404C3C50(&newline));}
