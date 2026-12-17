struct Record_1404DE670{unsigned __int64 unknown;void* header;char gap10[0x121-0x10];unsigned char kind;unsigned short flags;unsigned char mode;};
Record_1404DE670* sub_00000001404C9460(); // 0x00000001404C9460
struct Packet_1404DE670;
void sub_0000000140C041E0(Packet_1404DE670*); // 0x0000000140C041E0
void sub_00000001404D4910(void*); // 0x00000001404D4910
void sub_0000000140069E00(void*,const char*,unsigned __int64); // 0x0000000140069E00
extern void* g_00000001419F50A8; // 0x00000001419F50A8
extern int g_0000000141E15BF8; // 0x0000000141E15BF8
extern bool g_0000000141E15C14; // 0x0000000141E15C14
extern int g_0000000141E15C10; // 0x0000000141E15C10
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
struct Packet_1404DE670{void* header;int zero8,unknownC;void* data;unsigned short flags;unsigned char kind,unknown1B;int mode,zero20,profile;unsigned char property;};
// non-original: partial packet and opaque owner member views inferred from native field writes.
// 0x00000001404DE670
void sub_00000001404DE670(void* self){
 {auto record=sub_00000001404C9460();Packet_1404DE670 packet;
 packet.zero8=0;packet.header=record->header;packet.data=g_00000001419F50A8;packet.flags=record->flags;packet.zero20=0;
 packet.profile=g_0000000141E15C14?g_0000000141E15C10:-1;packet.kind=record->kind;packet.property=record->mode;packet.mode=g_0000000141E15BF8;
 sub_0000000140C041E0(&packet);}sub_00000001404D4910((char*)self+0x1110);sub_0000000140069E00((char*)self+0x1120,g_00000001415F6C40,0);
}

