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
void sub_00000001401553B0(const Binding*,const Input*,bool); // 0x00000001401553B0
extern Binding g_00000001419E7830[138]; // 0x00000001419E7830
extern unsigned g_0000000141EDADC8; // 0x0000000141EDADC8
struct Message{U64 target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xB0];bool bModal;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
struct ControllerAction_1401E3E90{void*vtbl;Input input;char gap20[0x40-0x08-sizeof(Input)];char gap40[0x0a];bool active;};
// Begins a controller action: posts the "ControllerActionBegin" input message with the 0x38-byte input record, sets the
// active flag, then (when no modal UI is up and outside mode 0) finds the first binding that matches the input and presses it.
// 0x00000001401E3E90
void sub_00000001401E3E90(ControllerAction_1401E3E90* self)
{
    auto action=sub_00000001400649B0("ontrollerActionBegin",0xaf63fe4c86022652ull);
    auto target=sub_00000001400649B0("nputMessage",0xaf64044c86023084ull);
    Message m;m.data=nullptr;m.target=target;m.action=action;m.flag=false;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m),&self->input,0x38);
    if(g_0000000141EF6910){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910,&m);}
    if(m.data){using Free=void(*)(void*,void*);auto a=reinterpret_cast<void***>(g_0000000141A87F18);reinterpret_cast<Free>((*a)[4])(a,m.data);}
    self->active=true;
    if((!g_0000000141EF6910||!g_0000000141EF6910->bModal)&&g_0000000141EDADC8!=0)
    {
        for(int i=0;i<138;++i)
        {
            Binding*binding=&g_00000001419E7830[i];
            if(sub_0000000140155210(binding,&self->input,0))
            {
                sub_00000001401553B0(binding,&self->input,true);
                break;
            }
        }
    }
}
