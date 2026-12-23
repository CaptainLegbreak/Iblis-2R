#include <string.h>
int sub_00000001400E7CB0(void*,void*,const char*,...); // 0x00000001400E7CB0
extern const unsigned short g_00000001416A79B0; // 0x00000001416A79B0
extern const unsigned char g_00000001416A79B2; // 0x00000001416A79B2
extern const char g_0000000141778FD0[]; // 0x0000000141778FD0
extern const char g_0000000141778FF8[]; // 0x0000000141778FF8
struct Callback_B69270{void*value;void(*function)(void*,void*,const char*);void*context;};
// Non-original observed five-slot callback ABI: text third and float fifth; second/fourth slots unobserved. Prefix copied as the native eight/two/one value pieces.
// 0x0000000140B69270
void sub_0000000140B69270(Callback_B69270*p,void*,const char*text,void*,float ratio){if(p->function){char buffer[512]="";double prefix=2.875076774914031e161;memcpy(buffer,&prefix,8);memcpy(buffer+8,&g_00000001416A79B0,2);buffer[10]=g_00000001416A79B2;if(ratio<1.f)sub_00000001400E7CB0(buffer+11,(void*)501,g_0000000141778FD0,text,1ull,(double)ratio);else sub_00000001400E7CB0(buffer+11,(void*)501,g_0000000141778FF8,text,1ull);p->function(p->context,p->value,buffer);}}
