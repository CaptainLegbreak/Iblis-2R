#include <cstring>
#include <xmmintrin.h>
int sub_00000001407AB1C0(const char*,unsigned int*); // 0x00000001407AB1C0
int sub_00000001407AB260(const char*,void*); // 0x00000001407AB260
struct Address_1407AEB50;
unsigned char sub_00000001407AE410(Address_1407AEB50*); // 0x00000001407AE410
void sub_00000001407AE820(Address_1407AEB50*,const char*); // 0x00000001407AE820
// non-original: inferred IPv4/IPv6 address representation and port fields.
struct Address_1407AEB50 {char prefix[0x60];unsigned char address[16];unsigned int kind,padding;unsigned short port;};
// 0x00000001407AEB50
unsigned char sub_00000001407AEB50(Address_1407AEB50* self,const char* text,unsigned short port){
 memset(self->address,0,24);self->port=port;
 unsigned int ipv4;
 if(sub_00000001407AB1C0(text,&ipv4)){memcpy(self->address,&ipv4,4);self->kind=1;return sub_00000001407AE410(self);}
 __m128 ipv6;
 if(sub_00000001407AB260(text,&ipv6)){memcpy(self->address,&ipv6,16);self->kind=2;return sub_00000001407AE410(self);}
 sub_00000001407AE820(self,text);return true;
}




