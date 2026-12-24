struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
#pragma pack(push,1)
struct Packet {unsigned char header,reserved;int field2;unsigned char field6;unsigned short field7,field9;unsigned char fieldB;unsigned short fieldC,fieldE;};
#pragma pack(pop)
// 0x000000014030E450
void sub_000000014030E450(Target_140313930* target,void*,void*,int value,unsigned char field6,unsigned short field7,unsigned short field9,unsigned char fieldB,unsigned short fieldC,unsigned short fieldE){Packet packet;packet.header=15;packet.reserved=0;packet.field2=value;packet.field6=field6;packet.field7=field7;packet.field9=field9;packet.fieldB=fieldB;packet.fieldC=fieldC;packet.fieldE=fieldE;if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}
