#include "D2Assert.h"
struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
#pragma pack(push,1)
struct Packet {unsigned char header,mode;int field2;unsigned char field6;unsigned short field7,field9;unsigned char fieldB,fieldC;};
#pragma pack(pop)
// 0x000000014030E370
void sub_000000014030E370(Target_140313930* target,void*,unsigned char mode,int value,unsigned char field6,unsigned short field7,unsigned short field9,unsigned char fieldB,unsigned char fieldC){Packet packet;packet.header=13;packet.mode=mode;packet.field2=value;packet.field6=field6;packet.field7=field7;packet.field9=field9;packet.fieldB=fieldB;packet.fieldC=fieldC;D2_ASSERT(mode<6);if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
