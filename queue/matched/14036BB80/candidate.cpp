struct StringRange_14035EB80 { const char* pBegin; const char* pEnd; };
struct IEventSink_14035EB80 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Send(int, StringRange_14035EB80*); };
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 { int nId; };
struct D2UnitStrc { int dwUnitType; char gap[4]; unsigned int dwUnitId; };
void sub_000000014035FA10(Target_14035EB80* pTarget); // 0x000000014035FA10
struct Level {char pad00[0x1f8];int id;};
struct RoomEx {char pad00[0x90];Level* level;};
struct D2ActiveRoomStrc {char pad00[0x18];RoomEx* roomEx;};
struct PlayerData {char pad00[0xf0];Target_14035EB80* target;};
struct Unit {int type;char pad04[0xc];PlayerData* player;char pad18[0x1a5];unsigned char version;};
D2ActiveRoomStrc* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs Same unit object as D2UnitStrc; local view includes player data and table-version fields.
unsigned char DATATBLS_GetActFromLevel(unsigned char,int); // 0x00000001402593D0
#pragma pack(push,1)
struct Packet5D {unsigned char header,mode,flags,state;unsigned short value;};
#pragma pack(pop)
inline unsigned char Version(Unit* p){if(!p)return 0;return p->version;}
inline Target_14035EB80* UnitGetClient(Unit* unit){if(!unit||unit->type!=0)return nullptr;return unit->player->target;}
inline void SendTarget(Target_14035EB80* target,Packet5D* input){Packet5D packet=*input;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
// 0x000000014036BB80
void sub_000000014036BB80(Unit* unit,int mode,unsigned char /* LTCG-specialized nAct */){auto room=UNITS_GetRoom(unit);if(room){int level=room->roomEx->level->id;if(!level)return;DATATBLS_GetActFromLevel(Version(unit),level);}Packet5D packet={};packet.header=0x5d;packet.flags=0;packet.state=12;packet.mode=mode;auto target=UnitGetClient(unit);SendTarget(target,&packet);}
