using U16=unsigned short;
using U64=unsigned long long;
U64 sub_000000014005FAB0(const char*,U64); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,U64); // 0x00000001405E7EA0
#pragma pack(push,1)
struct Binding{unsigned action;U16 key;unsigned type;};
#pragma pack(pop)
struct Input{char prefix[16];unsigned key;char gap14[4];bool down,repeat;};
bool sub_000000014012A190(const Binding*,const Input*,U16); // 0x000000014012A190
bool sub_000000014012A490(const unsigned*,void*,bool); // 0x000000014012A490
extern Binding g_00000001418F87D0[138]; // 0x00000001418F87D0
extern unsigned g_0000000141DEBB28; // 0x0000000141DEBB28
struct Message{U64 target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141998D18[]; // 0x0000000141998D18
struct ControllerAction_1401A1730{void*vtbl;Input input;char gap20[0x40-0x08-sizeof(Input)];char gap40[0x0a];bool active;};
// Ends a held controller action: posts the "ControllerActionEnd" input message with the 0x38-byte input record,
// clears the active flag, then (outside mode 0) finds the first binding that matches the input and releases it.
// 0x00000001401A1730
void sub_00000001401A1730(ControllerAction_1401A1730* self){if(!self->active)return;auto action=sub_000000014005FAB0("ontrollerActionEnd",0xaf63fe4c86022652ull);auto target=sub_000000014005FAB0("nputMessage",0xaf64044c86023084ull);Message m;m.data=nullptr;m.target=target;m.action=action;m.flag=false;sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m),&self->input,0x38);if(g_0000000141E076A8){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8,&m);}if(m.data){using Free=void(*)(void*,void*);auto a=reinterpret_cast<void***>(g_0000000141998D18);reinterpret_cast<Free>((*a)[4])(a,m.data);}self->active=false;if(g_0000000141DEBB28!=0){for(Binding*binding=g_00000001418F87D0;binding<g_00000001418F87D0+138;++binding){if(sub_000000014012A190(binding,&self->input,0)){sub_000000014012A490(&binding->action,&self->input,true);break;}}}}
