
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
struct Player{char pad[0xf0];Target_140313930* client;};struct Unit{int type;char pad[4];int id;char pad2[4];Player* data;};struct Unit_140333B90;
// non-original: volatile flag view keeps the native eager byte snapshot before nullable sender validation.
struct Node_140333B90{void* first;void* second;volatile unsigned char flag;};
Node_140333B90* sub_00000001403331D0(Unit_140333B90*,void*); // 0x1403331D0
inline int Id(Unit* unit){if(!unit)return -1;return unit->id;}
#pragma pack(push,1)
// non-original: reconstructed packet-value constructor captures the observed ID/flag fields.
struct Packet{unsigned char code;int id;unsigned char flag;Packet(int value,int state):code(0x8b),id(value),flag((unsigned char)state){}};
#pragma pack(pop)
inline void Send(Unit* unit,int flag,int id){if(!unit||unit->type!=0)return;Packet packet(id,flag);auto client=unit->data->client;if(!client)return;sub_00000001403147B0(client);int clientId=client->nId;StringRange_140313930 range={reinterpret_cast<const char*>(&packet),reinterpret_cast<const char*>(&packet)+sizeof(packet)};reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(clientId,&range);}
// non-original: established Unit prefix view cast adapts the canonical node lookup declaration name.
// 0x1403336A0
void sub_00000001403336A0(Unit* unit,Unit* other){auto node=sub_00000001403331D0(reinterpret_cast<Unit_140333B90*>(unit),other);if(Id(unit)!=Id(other)&&node){int flag=node->flag;int id=Id(other);Send(unit,flag,id);}}
