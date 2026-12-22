struct StringView_1401EB9D0{const char* data;unsigned long long size;};
extern void* g_00000001419F0968; // 0x00000001419F0968
int sub_0000000140212F60(char*,const char*,...); // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
void sub_0000000140204430(char*,unsigned short,unsigned short,int,bool); // 0x0000000140204430
// Non-original localization view is shared with the verified single-value formatter.
// 0x0000000140204520
void sub_0000000140204520(char* output,unsigned short prefix,unsigned short suffix,int minimum,int maximum,bool sign){if(minimum==maximum){sub_0000000140204430(output,prefix,suffix,minimum,false);return;}char number[32];const char* format;if(sign)format="+%d-%d";else format="%d-%d";sub_0000000140212F60(number,format,minimum,maximum);if(prefix!=0x1506)sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(prefix, g_00000001419F0968)));sub_0000000140BC5F20(output, 2048, number);if(suffix!=0x1506)sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(suffix, g_00000001419F0968)));StringView_1401EB9D0 newline={"newline",7};sub_0000000140BC5F20(output, 2048, (const char*)sub_00000001404C3C50(&newline));}




