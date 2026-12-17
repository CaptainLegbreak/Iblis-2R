#include <string.h>
using U64=unsigned long long;
struct Range{const unsigned char*first,*last;};
struct Sender{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void S4();virtual void S5();virtual void Send(Range*);};
extern char g_0000000141A24A90; // 0x0000000141A24A90
struct Settings_077F30{char prefix[12];unsigned stamp;};
extern Settings_077F30* g_0000000141E11688; // 0x0000000141E11688
extern unsigned g_0000000141EC15F0; // 0x0000000141EC15F0
extern unsigned g_0000000141D705B8; // 0x0000000141D705B8
extern unsigned g_0000000141D705BC; // 0x0000000141D705BC
#pragma pack(push,1)
struct StampPacket{unsigned char type;unsigned stamp;};
#pragma pack(pop)
// 0x0000000140145D30
void sub_0000000140145D30(const unsigned char*data,U64 size){unsigned char buffer[512];memcpy(buffer,data,size);Range range;if(*data<0x67){auto stamp=g_0000000141E11688->stamp;if(g_0000000141EC15F0!=stamp){g_0000000141EC15F0=stamp;StampPacket packet;packet.stamp=stamp;range={reinterpret_cast<unsigned char*>(&packet),reinterpret_cast<unsigned char*>(&packet)+sizeof packet};packet.type=0x6f;reinterpret_cast<Sender*>(&g_0000000141A24A90)->Send(&range);g_0000000141D705B8+=5;++g_0000000141D705BC;}}range={buffer,buffer+size};reinterpret_cast<Sender*>(&g_0000000141A24A90)->Send(&range);g_0000000141D705B8+=(unsigned)size;++g_0000000141D705BC;}
