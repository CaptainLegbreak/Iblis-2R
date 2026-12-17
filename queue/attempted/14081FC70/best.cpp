#include <cstring>
#include <xmmintrin.h>
int sub_000000014081C2E0(const char*,unsigned int*); // 0x000000014081C2E0
int sub_000000014081C380(const char*,void*); // 0x000000014081C380
struct Address_14081FC70;
unsigned char sub_000000014081F530(Address_14081FC70*); // 0x000000014081F530
void sub_000000014081F940(Address_14081FC70*,const char*); // 0x000000014081F940
// non-original: inferred IPv4/IPv6 address representation and port fields.
struct Address_14081FC70 {char prefix[0x60];unsigned char address[16];unsigned int kind,padding;unsigned short port;};
// 0x000000014081FC70
unsigned char sub_000000014081FC70(Address_14081FC70* self,const char* text,unsigned short port){
 memset(self->address,0,24);self->port=port;
 unsigned int ipv4;
 if(sub_000000014081C2E0(text,&ipv4)){memcpy(self->address,&ipv4,4);self->kind=1;return sub_000000014081F530(self);}
 __m128 ipv6;
 if(sub_000000014081C380(text,&ipv6)){memcpy(self->address,&ipv6,16);self->kind=2;return sub_000000014081F530(self);}
 sub_000000014081F940(self,text);return true;
}




