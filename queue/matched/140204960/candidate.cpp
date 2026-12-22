struct StringView_1401EB9D0{const char* data;unsigned long long size;};
extern void* g_00000001419F0968; // 0x00000001419F0968
int sub_0000000140212F60(char*,const char*,...); // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
// 0x0000000140204960
void sub_0000000140204960(char* output,unsigned short prefix,int value){int tenths=value*20/3;int whole=tenths/10;int part=tenths%10;if(whole<1)whole=1;char number[32];if(part)sub_0000000140212F60(number,"%d.%d",whole,part);else sub_0000000140212F60(number,"%d",whole);sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(prefix, g_00000001419F0968)));sub_0000000140BC5F20(output, 2048, number);const char* label;if(whole==1)label=((const char*)sub_00000001404C3B50(0x10C0, g_00000001419F0968));else label=((const char*)sub_00000001404C3B50(0x10B6, g_00000001419F0968));sub_0000000140BC5F20(output, 2048, label);StringView_1401EB9D0 newline={"newline",7};sub_0000000140BC5F20(output, 2048, (const char*)sub_00000001404C3C50(&newline));}

