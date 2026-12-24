// Non-original volatile flag snapshot preserves the observed single eager byte read before the min/max branch.
// Non-original two-field localization view, shared declarations copied actual203EC0.
struct StringView_1401A9400{const char* data;unsigned long long size;};
extern void* g_00000001419018F8; // 0x00000001419018F8
int sub_00000001401CFEF0(char*,const char*,...); // 0x00000001401CFEF0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
void sub_00000001401C10E0(char*,unsigned short,int,unsigned char); // 0x00000001401C10E0
// iblis: differs caller preserves the complete flag byte in fourth ABI slot; existing bool body tests its nonzero value.
// 0x00000001401C1960
void sub_00000001401C1960(char* output,unsigned short prefix,int minimum,int maximum,unsigned char sign,bool space){unsigned char signValue=*(volatile unsigned char*)&sign;if(minimum==maximum){sub_00000001401C10E0(output,prefix,minimum,signValue);return;}char number[32];StringView_1401A9400 key;const char* format;if(signValue)format="+%d-%d";else format="%d-%d";sub_00000001401CFEF0(number,format,minimum,maximum);sub_0000000140B4BB80(output, 2048, ((const char*)sub_0000000140477C70(prefix, g_00000001419018F8)));if(space){key={"space",5};sub_0000000140B4BB80(output, 2048, (const char*)sub_0000000140477D70(&key));}sub_0000000140B4BB80(output, 2048, number);key={"newline",7};sub_0000000140B4BB80(output, 2048, (const char*)sub_0000000140477D70(&key));}



