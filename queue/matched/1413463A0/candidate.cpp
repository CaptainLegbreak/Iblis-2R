#include <new>
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct String_0000000140BC1560{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];
String_0000000140BC1560(const char*,...); // 0x0000000140BC1560
};
struct Address_13463A0{unsigned int type;unsigned int pad4;const char*name;unsigned long long length;char pad18[0x18];unsigned int ipv4;unsigned short port;};
// Non-original address formatter tagged representation inferred from distinct four type cases and native network-octet extraction.
// 0x00000001413463A0
String_140035890*sub_00000001413463A0(Address_13463A0*p,String_140035890*out){switch(p->type){case 1:case 4:sub_000000014005CDA0(out,p->name,p->length);break;case 3:new(out) String_0000000140BC1560("[%s]:%d",p->name,(unsigned int)p->port);break;case 2:{auto ip=p->ipv4;if(!ip&&p->length)new(out) String_0000000140BC1560("%s:%d",p->name,(unsigned int)p->port);else new(out) String_0000000140BC1560("%u.%u.%u.%u:%u",ip&255,(ip>>8)&255,(ip>>16)&255,ip>>24,(unsigned int)p->port);break;}default:sub_000000014005CDA0(out,"[Unknown Type]",14);break;}return out;}


