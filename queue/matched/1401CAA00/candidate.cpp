struct StringView_1401A9400{const char* data;unsigned long long size;};
extern void* g_00000001419018F8; // 0x00000001419018F8
int sub_00000001401CFEF0(char*,const char*,...); // 0x00000001401CFEF0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
// 0x00000001401CAA00
void sub_00000001401CAA00(char* output,int minimum,int maximum,unsigned short suffix){if(minimum||maximum){char number[32];if(minimum && minimum==maximum)sub_00000001401CFEF0(number,"%d",minimum);else sub_00000001401CFEF0(number,"%d-%d",minimum,maximum);sub_0000000140B4BB80(output, 2048, ((const char*)sub_0000000140477C70(0x10E2, g_00000001419018F8)));sub_0000000140B4BB80(output, 2048, ((const char*)sub_0000000140477C70(suffix, g_00000001419018F8)));sub_0000000140B4BB80(output, 2048, number);sub_0000000140B4BB80(output, 2048, ((const char*)sub_0000000140477C70(0x10BE, g_00000001419018F8)));StringView_1401A9400 newline={"newline",7};sub_0000000140B4BB80(output, 2048, (const char*)sub_0000000140477D70(&newline));}}
