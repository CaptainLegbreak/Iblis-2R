using U16=unsigned short;
using U64=unsigned long long;
U64 sub_00000001400649B0(const char*,U64); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,U64); // 0x00000001406577E0
#pragma pack(push,1)
struct Binding{unsigned action;U16 key;unsigned type;};
#pragma pack(pop)
struct Input{char prefix[16];unsigned key;char gap14[4];bool down,repeat;};
bool sub_0000000140155210(const Binding*,const Input*,U16); // 0x0000000140155210
bool sub_0000000140155510(const unsigned*,void*,bool); // 0x0000000140155510
extern Binding g_00000001419E7830[138]; // 0x00000001419E7830
extern unsigned g_0000000141EDADC8; // 0x0000000141EDADC8
struct Message{U64 target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
struct ControllerAction_1401E3FC0{void*vtbl;Input input;char gap20[0x40-0x08-sizeof(Input)];char gap40[0x0a];bool active;};
// Ends a held controller action: posts the "ControllerActionEnd" input message with the 0x38-byte input record,
// clears the active flag, then (outside mode 0) finds the first binding that matches the input and releases it.
// 0x00000001401E3FC0
void sub_00000001401E3FC0(ControllerAction_1401E3FC0* self){if(!self->active)return;auto action=sub_00000001400649B0("ontrollerActionEnd",0xaf63fe4c86022652ull);auto target=sub_00000001400649B0("nputMessage",0xaf64044c86023084ull);Message m;m.data=nullptr;m.target=target;m.action=action;m.flag=false;sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m),&self->input,0x38);if(g_0000000141EF6910){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910,&m);}if(m.data){using Free=void(*)(void*,void*);auto a=reinterpret_cast<void***>(g_0000000141A87F18);reinterpret_cast<Free>((*a)[4])(a,m.data);}self->active=false;if(g_0000000141EDADC8!=0){for(Binding*binding=g_00000001419E7830;binding<g_00000001419E7830+138;++binding){if(sub_0000000140155210(binding,&self->input,0)){sub_0000000140155510(&binding->action,&self->input,true);break;}}}}
