struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
void sub_000000014035C980(Target_14035EB80*,void*,int,int,int,unsigned short,int,int,int); // 0x14035C980
// iblis: differs Observed caller forwards full32-bit mode; canonical sender consumes its low byte.
struct PlayerData{char pad[0xf0];Target_14035EB80* target;};struct Unit{int type;char pad[12];PlayerData* data;};
struct Fields{int a,b;unsigned short word;char pad[2];volatile int mode;int wide0,wide1,wide2;};
#pragma pack(push,1)
struct SmallPacket{unsigned char header,zero,mode;unsigned short word;int b,a;};
#pragma pack(pop)
inline Target_14035EB80* Client(Unit* unit){if(unit&&unit->type==0)return unit->data->target;return nullptr;}
inline void SendSmall(Unit* unit,int mode,unsigned short word,int b,int a){if(!unit||unit->type!=0)return;SmallPacket packet;packet.header=0x7a;packet.zero=1;packet.mode=mode;packet.word=word;auto client=unit->data->target;packet.b=b;packet.a=a;if(client){sub_000000014035FA10(client);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(client->nId,&range);}}
// 0x1403638D0
void sub_00000001403638D0(void*,Unit* unit,Fields* fields){if(!fields->wide0&&!fields->wide1)SendSmall(unit,fields->mode,fields->word,fields->b,fields->a);else sub_000000014035C980(Client(unit),unit,fields->mode,fields->a,fields->b,fields->word,fields->wide2,fields->wide0,fields->wide1);}
