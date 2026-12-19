#include <string.h>
int sub_00000001400E7CB0(void*,void*,const char*,...); // 0x00000001400E7CB0
extern const char g_0000000141778FD0[]; // 0x0000000141778FD0
extern const char g_0000000141778FF8[]; // 0x0000000141778FF8
struct Callback_B2CA70{void*value;void(*function)(void*,void*,const char*);void*context;};
// Non-original callback prefix and fourth-slot float ABI inferred from the native XMM3 read. Third slot is unobserved.
// Labelled volatile prefix value preserves the observed scalar build/copy phase.
// 0x0000000140B2CA70
void sub_0000000140B2CA70(Callback_B2CA70*p,const char*text,void*,float ratio){if(p->function){char buffer[512]="";volatile unsigned int prefix=0x74636174;unsigned int word=prefix;memcpy(buffer,&word,4);buffer[4]='.';if(ratio<1.0f)sub_00000001400E7CB0(buffer+5,(void*)507,g_0000000141778FD0,text,1ull,(double)ratio);else sub_00000001400E7CB0(buffer+5,(void*)507,g_0000000141778FF8,text,1ull);p->function(p->context,p->value,buffer);}}
