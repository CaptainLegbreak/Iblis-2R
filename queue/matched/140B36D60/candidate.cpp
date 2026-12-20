#include <string.h>
int sub_00000001400E7CB0(void*,void*,const char*,...); // 0x00000001400E7CB0
extern const char g_0000000141778FE8[]; // 0x0000000141778FE8
extern const char g_0000000141779008[]; // 0x0000000141779008
struct Callback_B2CA70{void*value;void(*function)(void*,void*,const char*);void*context;};
// Sends a timing stat ("tact.<name>:<ms>|ms", with a sample rate when it is below 1) through the callback.
// Labelled volatile prefix value preserves the observed scalar build/copy phase, as in the counter sibling.
// 0x0000000140B36D60
void sub_0000000140B36D60(Callback_B2CA70*p,const char*text,long long value,float ratio){if(p->function){char buffer[512]="";volatile unsigned int prefix=0x74636174;unsigned int word=prefix;memcpy(buffer,&word,4);buffer[4]='.';if(ratio<1.0f)sub_00000001400E7CB0(buffer+5,(void*)507,g_0000000141779008,text,value,(double)ratio);else sub_00000001400E7CB0(buffer+5,(void*)507,g_0000000141778FE8,text,value);p->function(p->context,p->value,buffer);}}
