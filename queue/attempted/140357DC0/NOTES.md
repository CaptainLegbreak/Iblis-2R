
## 2r-lanes0709-esk (esk), 2026-12-16 20:12:19

175 vs173B, only extra instruction XOR EDX,EDX at+9A for the verified sender35E3C0 second formal pUnused=nullptr. Original omits it. Original verified definition in queue/matched/14035E3C0/candidate.cpp proves second formal void* is unused throughout complete packet0x2A sender. Gold getter, client extraction, saved registers, frame, all arguments/calls otherwise match. Exposed complete genuine sender body with labelled noinline boundary did not drop setup; not adopted. Needs owner-reviewed general unused-argument LTCG normalization, not a wrong no-arg or empty-type declaration. No manual code-byte patch or normalizer/tool edits done. Full honest source below.

```cpp
struct StatList;struct StatRecord;struct Record_1400F94C0 {char data[0x144];};
struct Target_14035EB80;
struct PlayerData {char pad00[0xf0];Target_14035EB80* client;};
struct Unit {int type;char pad04[0xc];PlayerData* player;char pad18[0x70];StatList* stats;char pad90[0x12d];unsigned char version;};
struct Holder {Unit* unit;};
struct Context {Holder* holder;bool changed;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
void sub_000000014035E3C0(Target_14035EB80*,void*,unsigned char,int,int,unsigned char); // 0x000000014035E3C0
inline int Gold(Unit* unit){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400F94C0(unit->version,14);if(!record)return 0;return sub_0000000140250F10(stats,0xe0000,reinterpret_cast<StatRecord*>(record));}
inline Target_14035EB80* Client(Unit* unit){if(!unit||unit->type!=0)return nullptr;return unit->player->client;}
// 0x0000000140357DC0
void sub_0000000140357DC0(Context* context){if(context->changed){int value=Gold(context->holder->unit);auto client=Client(context->holder->unit);sub_000000014035E3C0(client,nullptr,9,value,-1,0);}}


```
