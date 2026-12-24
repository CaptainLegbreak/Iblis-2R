struct StringRange_140313930 { const char* pBegin; const char* pEnd; };
struct IEventSink_140313930 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_140313930*); };
extern char g_0000000141915830[]; // 0x0000000141915830
struct Target_140313930 { int nId; };
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
#pragma pack(push,1)
struct Packet {unsigned char header,mode;unsigned short field2;int field4,field8,fieldC,field10,field14;};
#pragma pack(pop)
// 0x0000000140311730
void sub_0000000140311730(Target_140313930* target,void*,unsigned char mode,int field8,int field4,unsigned short field2,int fieldC,int field10,int field14){Packet packet;packet.header=0x81;packet.mode=mode;packet.field4=field4;packet.field2=field2;packet.field8=field8;packet.fieldC=fieldC;packet.field10=field10;packet.field14=field14;if(target){sub_00000001403147B0(target);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(target->nId,&range);}}

