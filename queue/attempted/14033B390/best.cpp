#include "D2Assert.h"
struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};
struct D2UnitStrc{int type;int pad;int id;char pad2[0x2c];Path* path;char pad3[0xd0];unsigned char mode;};
struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct Packet {unsigned char header,reserved;int field2;unsigned char field6;unsigned short field7,field9;unsigned char fieldB;unsigned short fieldC,fieldE;};
#pragma pack(pop)
__declspec(noinline)
// 0x0000000140359730
static void sub_0000000140359730(Target_14035EB80* target,void*,void*,int value,unsigned char field6,unsigned short field7,unsigned short field9,unsigned char fieldB,unsigned short fieldC,unsigned short fieldE){Packet packet;packet.header=15;packet.reserved=0;packet.field2=value;packet.field6=field6;packet.field7=field7;packet.field9=field9;packet.fieldB=fieldB;packet.fieldC=fieldC;packet.fieldE=fieldE;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}

struct Choice{unsigned char value;char pad[15];};
extern Choice g_00000001419F0218[]; // 0x1419F0218
inline int GetX(int type,Path* path){switch(type){case 2:case 4:case 5:return path->staticX;default:if(path)return path->x;return 0;}}
inline int GetY(int type,Path* path){switch(type){case 2:case 4:case 5:return path->staticY;default:if(path)return path->y;return 0;}}
// 0x14033B390
void sub_000000014033B390(void*,D2UnitStrc* unit,Target_14035EB80* client,int index){D2_ASSERT(unit);D2_ASSERT(unit->type!=5);Path* path=unit->path;unsigned char mode=unit->mode;int y=GetY(unit->type,path),x=GetX(unit->type,path);auto words=reinterpret_cast<unsigned short*>(path);unsigned short a=words[8],b=words[9];
// non-original: preserve the observed unused second/third ABI slots using the already-read path words; canonical sender ignores both.
sub_0000000140359730(client,nullptr,nullptr,unit->id,g_00000001419F0218[index].value,a,b,mode,(unsigned short)x,(unsigned short)y);}
