struct StringView_1401EB9D0{const char* data;unsigned long long size;};
extern void* g_00000001419F0968; // 0x00000001419F0968
int sub_0000000140212F60(char*,const char*,...); // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// 0x000000014020D990
void sub_000000014020D990(char* output,int minimum,int maximum,unsigned short suffix){if(minimum||maximum){char number[32];if(minimum && minimum==maximum)sub_0000000140212F60(number,"%d",minimum);else sub_0000000140212F60(number,"%d-%d",minimum,maximum);sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(0x10E2, g_00000001419F0968)));sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(suffix, g_00000001419F0968)));sub_0000000140BC5F20(output, 2048, number);sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(0x10BE, g_00000001419F0968)));StringView_1401EB9D0 newline={"newline",7};sub_0000000140BC5F20(output, 2048, (const char*)sub_00000001404C3C50(&newline));}}
