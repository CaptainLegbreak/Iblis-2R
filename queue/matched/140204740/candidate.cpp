// Non-original volatile flag snapshot preserves the observed single eager byte read before the min/max branch.
// Non-original two-field localization view, shared declarations copied actual203EC0.
struct StringView_1401EB9D0{const char* data;unsigned long long size;};
extern void* g_00000001419F0968; // 0x00000001419F0968
int sub_0000000140212F60(char*,const char*,...); // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
void sub_0000000140203EC0(char*,unsigned short,int,unsigned char); // 0x0000000140203EC0
// iblis: differs caller preserves the complete flag byte in fourth ABI slot; existing bool body tests its nonzero value.
// 0x0000000140204740
void sub_0000000140204740(char* output,unsigned short prefix,int minimum,int maximum,unsigned char sign,bool space){unsigned char signValue=*(volatile unsigned char*)&sign;if(minimum==maximum){sub_0000000140203EC0(output,prefix,minimum,signValue);return;}char number[32];StringView_1401EB9D0 key;const char* format;if(signValue)format="+%d-%d";else format="%d-%d";sub_0000000140212F60(number,format,minimum,maximum);sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(prefix, g_00000001419F0968)));if(space){key={"space",5};sub_0000000140BC5F20(output, 2048, (const char*)sub_00000001404C3C50(&key));}sub_0000000140BC5F20(output, 2048, number);key={"newline",7};sub_0000000140BC5F20(output, 2048, (const char*)sub_00000001404C3C50(&key));}



