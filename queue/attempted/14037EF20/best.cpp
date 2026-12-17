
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
struct Player{char pad[0xf0];Target_14035EB80* client;};struct Unit{int type;char pad[4];int id;char pad2[4];Player* data;};struct Unit_14037F410;
// non-original: volatile flag view keeps the native eager byte snapshot before nullable sender validation.
struct Node_14037F410{void* first;void* second;volatile unsigned char flag;};
Node_14037F410* sub_000000014037EA50(Unit_14037F410*,void*); // 0x14037EA50
inline int Id(Unit* unit){if(!unit)return -1;return unit->id;}
#pragma pack(push,1)
// non-original: reconstructed packet-value constructor captures the observed ID/flag fields.
struct Packet{unsigned char code;int id;unsigned char flag;Packet(int value,int state):code(0x8b),id(value),flag((unsigned char)state){}};
#pragma pack(pop)
inline void Send(Unit* unit,int flag,int id){if(!unit||unit->type!=0)return;Packet packet(id,flag);auto client=unit->data->client;if(!client)return;sub_000000014035FA10(client);int clientId=client->nId;StringRange_14035EB80 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(clientId,&range);}
// non-original: established Unit prefix view cast adapts the canonical node lookup declaration name.
// 0x14037EF20
void sub_000000014037EF20(Unit* unit,Unit* other){auto node=sub_000000014037EA50(reinterpret_cast<Unit_14037F410*>(unit),other);if(Id(unit)!=Id(other)&&node){int flag=node->flag;int id=Id(other);Send(unit,flag,id);}}
