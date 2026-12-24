struct StatList;struct StatRecord;struct Record_1400DD5D0 {char data[0x144];};
struct Target_140313930;
struct PlayerData {char pad00[0xf0];Target_140313930* client;};
struct Unit {int type;char pad04[0xc];PlayerData* player;char pad18[0x70];StatList* stats;char pad90[0x12d];unsigned char version;};
struct Holder {Unit* unit;};
struct Context {Holder* holder;bool changed;};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
void sub_0000000140313170(Target_140313930*,void*,unsigned char,int,int,unsigned char); // 0x0000000140313170
inline int Gold(Unit* unit){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400DD5D0(unit->version,14);if(!record)return 0;return sub_000000014020BB70(stats,0xe0000,reinterpret_cast<StatRecord*>(record));}
inline Target_140313930* Client(Unit* unit){if(!unit||unit->type!=0)return nullptr;return unit->player->client;}
// 0x000000014030CBA0
void sub_000000014030CBA0(Context* context){if(context->changed){int value=Gold(context->holder->unit);auto client=Client(context->holder->unit);sub_0000000140313170(client,nullptr,9,value,-1,0);}}

// non-original: preserve the retail call boundary while exposing the complete verified sender body to show its unused second formal.
struct StringRange_140313170
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140313170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313170* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct Packet_140313170
{
    unsigned char nCommand;                 // 0x00
    unsigned char nValue6;                  // 0x01
    unsigned char nValue3;                  // 0x02
    int nZero;                              // 0x03
    int nValue5;                            // 0x07
    int nValue4;                            // 0x0B
};
#pragma pack(pop)

// Sends packet 0x2A with the given values to the target's client.
// 0x0000000140313170
__declspec(noinline) void sub_0000000140313170(Target_140313930* pTarget, void* pUnused, unsigned char nValue3, int nValue4, int nValue5, unsigned char nValue6)
{
    Packet_140313170 tPacket;
    tPacket.nValue5 = nValue5;
    tPacket.nValue6 = nValue6;
    tPacket.nZero = 0;
    tPacket.nCommand = 0x2A;
    tPacket.nValue3 = nValue3;
    tPacket.nValue4 = nValue4;
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        StringRange_140313170 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313170*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
    }
}
