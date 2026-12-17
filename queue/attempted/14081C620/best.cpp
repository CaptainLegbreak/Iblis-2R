#include <string.h>
#include <intrin.h>
extern "C" __declspec(dllimport) unsigned long __stdcall htonl(unsigned long);
struct Address_81C620{unsigned char bytes[16];unsigned int kind;unsigned int padding14;};
inline void SetV4_81C620(Address_81C620* p,unsigned int value){_ReadWriteBarrier();memset(p,0,24);p->kind=1;unsigned int converted=htonl(value);memcpy(p->bytes,&converted,4);}
// Canonicalizes IPv4 and convertible IPv6 addresses while preserving other address representations.
// 0x000000014081C620
void sub_000000014081C620(Address_81C620* p){switch(p->kind){case 0:memset(p,0,24);break;case 1:{unsigned int value;memcpy(&value,p->bytes,4);memset(p,0,24);if(value){p->kind=1;memcpy(p->bytes,&value,4);}break;}case 2:{for(long long i=0;i<10;++i)if(p->bytes[i])return;unsigned int value=p->bytes[12];value=(value<<8)|p->bytes[13];value=(value<<8)|p->bytes[14];value=(value<<8)|p->bytes[15];unsigned int marker=((unsigned int)p->bytes[10]<<8)|p->bytes[11];if(marker&&marker!=65535)return;if(value==1)SetV4_81C620(p,0x7f000001);else SetV4_81C620(p,value);break;}default:break;}}


