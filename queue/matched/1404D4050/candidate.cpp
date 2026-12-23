using U64=unsigned long long;
U64 sub_00000001400649B0(const char*,U64); // 0x1400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,U64); // 0x1406577E0
struct UI{void**table;};
extern UI*g_0000000141EF6910; // 0x141EF6910
struct IAllocator_1406577E0{virtual void S0();virtual void*Alloc(U64,int);virtual void S2();virtual void S3();virtual void Free(void*);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Message{U64 target,action;void*data;bool flag;Message(U64 t,U64 a):data(nullptr),flag(true){target=t;action=a;}UI*Finish(){auto ui=g_0000000141EF6910;if(ui){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(ui->table[4])(ui,this);ui=g_0000000141EF6910;}if(data){reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(data);ui=g_0000000141EF6910;}return ui;}void SendTo(UI*ui){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(ui->table[4])(ui,this);if(data)reinterpret_cast<IAllocator_1406577E0*>((char*)&g_0000000141A87F18)->Free(data);}};
// non-original Message constructor/Finish groups the actual two-hash fields, payload lifetime and UI reloads; callback uses observed physical slot4 ABI. Literal suffixes and incoming hashes are actual native arguments.
// 0x1404D4050
void sub_00000001404D4050(){auto open=sub_00000001400649B0("penPanel",0xaf64024c86022d1eull);auto panel=sub_00000001400649B0("anelManager",0xaf640d4c86023fcfull);Message first(panel,open);sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&first),"MainMenuLinks",14);first.flag=true;auto ui=first.Finish();auto update=sub_00000001400649B0("heckUpdateLinks",0xaf63fe4c86022652ull);auto menu=sub_00000001400649B0("ainMenuHD",0xaf64004c860229b8ull);Message second(menu,update);if(ui)second.SendTo(ui);}
