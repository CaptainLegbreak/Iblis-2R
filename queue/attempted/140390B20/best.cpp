#include <cstring>
#include <intrin.h>
struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80{int nId;};
void sub_000000014035FA10(Target_14035EB80*); // 0x000000014035FA10
struct Quest{int id;char pad[0xc8];unsigned short value;char tail[0x242];Quest* next;};
struct Quests{Quest* first;};
struct Game{char pad[0x21d8];Quests* quests;};
struct Player{char pad[0xf0];Target_14035EB80* client;};
struct Unit{int type;char pad[12];Player* player;};
#pragma pack(push,1)
// non-original: reconstructed explicit packet copy-constructor boundary; original packet class identity unknown.
struct Packet{unsigned char command;unsigned short quest,value;unsigned char data[10];Packet(){}Packet(const Packet& other){memcpy(this,&other,sizeof(Packet));}};
#pragma pack(pop)
inline void Send(Target_14035EB80* client,Packet packet){if(client){sub_000000014035FA10(client);StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(client->nId,&range);}}
inline Packet Make(Game* game){Packet packet;packet.quest=36;memset(packet.data,0,10);packet.command=0x50;Quest* quest=nullptr;if(game->quests)for(auto p=game->quests->first;p;p=p->next)if(p->id==36){quest=p;break;}packet.value=quest->value;return packet;}
// 0x140390B20
void sub_0000000140390B20(Game* game,Unit* unit){Target_14035EB80* client=nullptr;if(unit&&unit->type==0)client=unit->player->client;Packet packet=Make(game);Send(client,packet);}
