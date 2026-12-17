#include "D2Assert.h"
struct StringRange_14035EB80 {const char* pBegin;const char* pEnd;};
struct IEventSink_14035EB80 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Send(int,StringRange_14035EB80*);};
extern char g_0000000141A04A30[]; // 0x0000000141A04A30
struct Target_14035EB80 {int nId;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
struct QuestData {unsigned char data[96];};
struct QuestList {char pad[12];int count;QuestData** records;};
struct Game {char pad[0x21d8];QuestList* quests;};
#pragma pack(push,1)
struct Packet {unsigned char header;QuestData data;};
#pragma pack(pop)
// 0x0000000140368380
void sub_0000000140368380(Game* game,Target_14035EB80* target){auto quests=game->quests;D2_ASSERT(quests->count);Packet packet;packet.header=0x29;packet.data=**quests->records;if(target){sub_000000014035FA10(target);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(target->nId,&range);}}
