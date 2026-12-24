#include <cstring>
// Non-original typed column view of the observed8-byte Huffman nodes; no table contents reproduced.
struct HuffmanNode{unsigned short reserved;short one,zero;unsigned short symbol;};
extern const HuffmanNode g_DecodeNodes[]; // 0x000000014156E0A0
unsigned sub_000000014075C540(void*,int); // 0x000000014075C540
// 0x0000000140226C00
unsigned sub_0000000140226C00(void* stream){unsigned result=0,count=0,shift=0;const char* one=(const char*)&g_DecodeNodes[0].one;const char* zero=(const char*)&g_DecodeNodes[0].zero;const char* symbol=(const char*)&g_DecodeNodes[0].symbol;do{long long offset=0xff0;unsigned short value;do{const char* column=sub_000000014075C540(stream,1)?one:zero;short child;memcpy(&child,column+offset,2);offset=(long long)child*8;memcpy(&value,symbol+offset,2);}while(value==0xffff);result|=(unsigned)(unsigned char)value<<shift;++count;shift+=8;}while(count<4);return result;}
