struct StringView_1401A9400{const char* data;unsigned long long size;};
extern void* g_00000001419018F8; // 0x00000001419018F8
int sub_00000001401CFEF0(char*,const char*,...); // 0x00000001401CFEF0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
// 0x00000001401C1B80
void sub_00000001401C1B80(char* output,unsigned short prefix,int value){int tenths=value*20/3;int whole=tenths/10;int part=tenths%10;if(whole<1)whole=1;char number[32];if(part)sub_00000001401CFEF0(number,"%d.%d",whole,part);else sub_00000001401CFEF0(number,"%d",whole);sub_0000000140B4BB80(output, 2048, ((const char*)sub_0000000140477C70(prefix, g_00000001419018F8)));sub_0000000140B4BB80(output, 2048, number);const char* label;if(whole==1)label=((const char*)sub_0000000140477C70(0x10C0, g_00000001419018F8));else label=((const char*)sub_0000000140477C70(0x10B6, g_00000001419018F8));sub_0000000140B4BB80(output, 2048, label);StringView_1401A9400 newline={"newline",7};sub_0000000140B4BB80(output, 2048, (const char*)sub_0000000140477D70(&newline));}

