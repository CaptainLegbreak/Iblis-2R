#include <new>
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct String_0000000140B47220{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];
String_0000000140B47220(const char*,...); // 0x0000000140B47220
};
struct Address_13463A0{unsigned int type;unsigned int pad4;const char*name;unsigned long long length;char pad18[0x18];unsigned int ipv4;unsigned short port;};
// Non-original address formatter tagged representation inferred from distinct four type cases and native network-octet extraction.
// 0x00000001412BF6B0
String_1400357E0*sub_00000001412BF6B0(Address_13463A0*p,String_1400357E0*out){switch(p->type){case 1:case 4:sub_000000014005CDB0(out,p->name,p->length);break;case 3:new(out) String_0000000140B47220("[%s]:%d",p->name,(unsigned int)p->port);break;case 2:{auto ip=p->ipv4;if(!ip&&p->length)new(out) String_0000000140B47220("%s:%d",p->name,(unsigned int)p->port);else new(out) String_0000000140B47220("%u.%u.%u.%u:%u",ip&255,(ip>>8)&255,(ip>>16)&255,ip>>24,(unsigned int)p->port);break;}default:sub_000000014005CDB0(out,"[Unknown Type]",14);break;}return out;}


