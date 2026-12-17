#include <intrin.h>
#include <string.h>
extern const char g_00000001416A9258[]; // 0x00000001416A9258
extern const char g_00000001416A6424[]; // 0x00000001416A6424
// Non-original observed bounded hexadecimal helper; source and output extents are separate runtime inputs.
inline void Hex_B722B0(char* out,long long capacity,const unsigned char* source,unsigned long long size){if(out){char* current=out;char* end=out+capacity;unsigned long long i=0;if(current<end){unsigned long long remaining=capacity;for(;current<end;current+=2,++i,remaining-=2){if(i>=size||(long long)remaining<2)break;unsigned long long value=source[i];*current=g_00000001416A9258[value>>4];current[1]=g_00000001416A9258[value&15];}}if(current!=out+size*2)*out=0;else*current=0;}}
// Formats a two-digit index bucket and eight-digit version followed by .idx.
// 0x0000000140B722B0
void sub_0000000140B722B0(char* out,void*,unsigned int bucket,unsigned int version){out[0]='0';out[1]=bucket<16?g_00000001416A9258[bucket]:0;unsigned int swapped=_byteswap_ulong(version);Hex_B722B0(out+2,12,(unsigned char*)&swapped,4);memcpy(out+10,g_00000001416A6424,5);}





