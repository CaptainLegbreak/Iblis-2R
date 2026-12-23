using U64=unsigned long long;
U64 sub_00000001400649B0(const char*,U64); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,U64); // 0x00000001406577E0
struct UI{void**table;char gap8[0xb0];bool consumed;};
extern UI*g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern unsigned g_0000000141EDADC8; // 0x0000000141EDADC8
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
struct Binding{void(*down)();void(*up)();bool repeat,allowed,pressed;};
extern Binding g_00000001419912E0[]; // 0x00000001419912E0
struct Message{U64 target,action;void*data;bool flag;Message(const unsigned*source,const char*actionText){auto actionValue=sub_00000001400649B0(actionText,0xaf63ff4c86022805ull);auto targetValue=sub_00000001400649B0("nputMessage",0xaf64044c86023084ull);data=nullptr;target=targetValue;action=actionValue;flag=false;sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this),source,4);}UI* Finish(){auto ui=g_0000000141EF6910;if(ui){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(ui->table[4])(ui,this);ui=g_0000000141EF6910;}if(data){using Free=void(*)(void*,void*);auto allocator=reinterpret_cast<void***>((char*)&g_0000000141A87F18);reinterpret_cast<Free>((*allocator)[4])(allocator,data);ui=g_0000000141EF6910;}return ui;}};
// non-original: Message::Finish groups actual dispatch and owned-data cleanup, returning the current UI snapshot after each real external call.
// non-original: physical event virtualslot and packed binding prefix views preserve observed data-bearing object layouts.
// 0x0000000140155510
bool sub_0000000140155510(const unsigned*key,void*,bool manual){bool pressed=g_00000001419912E0[*key].pressed;g_00000001419912E0[*key].pressed=false;if(g_0000000141EDADC8==2&&!g_00000001419912E0[*key].allowed)return false;UI*ui;{Message message(key,"indingUp");ui=message.Finish();}if(ui&&ui->consumed)return true;auto&binding=g_00000001419912E0[*key];auto callback=binding.up;if(callback&&pressed&&(binding.repeat||manual||!g_0000000141EBE4B7)){callback();return true;}return false;}
