struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
#pragma pack(push,1)
struct Packet {unsigned char header,reserved;int field2;unsigned char field6;unsigned short field7,field9;unsigned char fieldB;unsigned short fieldC,fieldE;};
#pragma pack(pop)
// 0x0000000140359730
void sub_0000000140359730(Target_14035EB80* target,void*,void*,int value,unsigned char field6,unsigned short field7,unsigned short field9,unsigned char fieldB,unsigned short fieldC,unsigned short fieldE){Packet packet;packet.header=15;packet.reserved=0;packet.field2=value;packet.field6=field6;packet.field7=field7;packet.field9=field9;packet.fieldB=fieldB;packet.fieldC=fieldC;packet.fieldE=fieldE;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
