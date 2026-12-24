struct Record_140491E90{unsigned __int64 unknown;void* header;char gap10[0x121-0x10];unsigned char kind;unsigned short flags;unsigned char mode;};
Record_140491E90* sub_000000014047D030(); // 0x000000014047D030
struct Packet_140491E90;
void sub_0000000140B89760(Packet_140491E90*); // 0x0000000140B89760
void sub_00000001404881F0(void*); // 0x00000001404881F0
void sub_00000001400648B0(void*,const char*,unsigned __int64); // 0x00000001400648B0
extern void* g_0000000141906378; // 0x0000000141906378
extern int g_0000000141D26978; // 0x0000000141D26978
extern bool g_0000000141D26994; // 0x0000000141D26994
extern int g_0000000141D26990; // 0x0000000141D26990
extern const char g_0000000141568C30[]; // 0x0000000141568C30
struct Packet_140491E90{void* header;int zero8,unknownC;void* data;unsigned short flags;unsigned char kind,unknown1B;int mode,zero20,profile;unsigned char property;};
// non-original: partial packet and opaque owner member views inferred from native field writes.
// 0x0000000140491E90
void sub_0000000140491E90(void* self){
 {auto record=sub_000000014047D030();Packet_140491E90 packet;
 packet.zero8=0;packet.header=record->header;packet.data=g_0000000141906378;packet.flags=record->flags;packet.zero20=0;
 packet.profile=g_0000000141D26994?g_0000000141D26990:-1;packet.kind=record->kind;packet.property=record->mode;packet.mode=g_0000000141D26978;
 sub_0000000140B89760(&packet);}sub_00000001404881F0((char*)self+0x1110);sub_00000001400648B0((char*)self+0x1120,g_0000000141568C30,0);
}

