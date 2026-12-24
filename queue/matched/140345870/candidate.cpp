#include <cstring>
#include <intrin.h>
struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930{int nId;};
void sub_00000001403147B0(Target_140313930*); // 0x00000001403147B0
struct Quest{int id;char pad[0xc8];unsigned short value;char tail[0x242];Quest* next;};
struct Quests{Quest* first;};
struct Game{char pad[0x21d8];Quests* quests;};
struct Player{char pad[0xf0];Target_140313930* client;};
struct Unit{int type;char pad[12];Player* player;};
#pragma pack(push,1)
// non-original: reconstructed explicit packet copy-constructor boundary; original packet class identity unknown.
struct Packet{unsigned char command;unsigned short quest,value;unsigned char data[10];};
#pragma pack(pop)
inline void Send(Target_140313930* client,const void* data,int size){Packet packet;memcpy(&packet,data,size);if(client){sub_00000001403147B0(client);StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+size};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(client->nId,&range);}}
inline Packet Make(Game* game){Packet packet={};packet.command=0x50;packet.quest=36;Quest* quest=nullptr;if(game->quests)for(auto p=game->quests->first;p;p=p->next)if(p->id==36){quest=p;break;}packet.value=quest->value;return packet;}
// 0x140345870
void sub_0000000140345870(Game* game,Unit* unit){Target_140313930* client;if(unit&&unit->type==0)client=unit->player->client;else client=nullptr;Packet packet=Make(game);Send(client,&packet,sizeof(packet));}
