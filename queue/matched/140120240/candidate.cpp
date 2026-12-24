#include <string.h>
using U64=unsigned long long;
struct Range{const unsigned char*first,*last;};
struct Sender{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void S4();virtual void S5();virtual void Send(Range*);};
extern char g_0000000141935890; // 0x0000000141935890
struct Settings_077F30{char prefix[12];unsigned stamp;};
extern Settings_077F30* g_0000000141D22448; // 0x0000000141D22448
extern unsigned g_0000000141DD2318; // 0x0000000141DD2318
extern unsigned g_0000000141C813B8; // 0x0000000141C813B8
extern unsigned g_0000000141C813BC; // 0x0000000141C813BC
#pragma pack(push,1)
struct StampPacket{unsigned char type;unsigned stamp;};
#pragma pack(pop)
// 0x0000000140120240
void sub_0000000140120240(const unsigned char*data,U64 size){unsigned char buffer[512];memcpy(buffer,data,size);Range range;if(*data<0x67){auto stamp=g_0000000141D22448->stamp;if(g_0000000141DD2318!=stamp){g_0000000141DD2318=stamp;StampPacket packet;packet.stamp=stamp;range={reinterpret_cast<unsigned char*>(&packet),reinterpret_cast<unsigned char*>(&packet)+sizeof packet};packet.type=0x6f;reinterpret_cast<Sender*>(&g_0000000141935890)->Send(&range);g_0000000141C813B8+=5;++g_0000000141C813BC;}}range={buffer,buffer+size};reinterpret_cast<Sender*>(&g_0000000141935890)->Send(&range);g_0000000141C813B8+=(unsigned)size;++g_0000000141C813BC;}
