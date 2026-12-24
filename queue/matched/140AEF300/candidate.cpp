#include <string.h>
int sub_00000001400D05A0(void*,void*,const char*,...); // 0x00000001400D05A0
extern const unsigned short g_00000001415C1A38; // 0x00000001415C1A38
extern const unsigned char g_00000001415C1A3A; // 0x00000001415C1A3A
struct Callback_B69270{void*value;void(*function)(void*,void*,const char*);void*context;};
// Non-original observed five-slot callback ABI: text third and float fifth; second/fourth slots unobserved. Prefix copied as the native eight/two/one value pieces.
// 0x0000000140AEF300
void sub_0000000140AEF300(Callback_B69270*p,void*,const char*text,void*,float ratio){if(p->function){char buffer[512]="";double prefix=2.875076774914031e161;memcpy(buffer,&prefix,8);memcpy(buffer+8,&g_00000001415C1A38,2);buffer[10]=g_00000001415C1A3A;if(ratio<1.f)sub_00000001400D05A0(buffer+11,(void*)501,"%s:%lld|c|@%0.2f\n",text,1ull,(double)ratio);else sub_00000001400D05A0(buffer+11,(void*)501,"%s:%lld|c\n",text,1ull);p->function(p->context,p->value,buffer);}}
