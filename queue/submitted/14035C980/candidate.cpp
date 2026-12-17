struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct Packet {unsigned char header,mode;unsigned short field2;int field4,field8,fieldC,field10,field14;};
#pragma pack(pop)
// 0x000000014035C980
void sub_000000014035C980(Target_14035EB80* target,void*,unsigned char mode,int field8,int field4,unsigned short field2,int fieldC,int field10,int field14){Packet packet;packet.header=0x81;packet.mode=mode;packet.field4=field4;packet.field2=field2;packet.field8=field8;packet.fieldC=fieldC;packet.field10=field10;packet.field14=field14;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}

