void sub_000000014014D2D0(); // 0x000000014014D2D0
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// Non-original carrier/physical dispatch names, same verified D01A40 message shape.
// 0x000000014014D480
void sub_000000014014D480(int value){sub_000000014014D2D0();auto action=sub_00000001400649B0("layVideo",0xaf640d4c86023fcfull);auto target=sub_00000001400649B0("rogressionMessage",0xaf640d4c86023fcfull);Message m;m.data=nullptr;m.target=target;m.action=action;m.flag=false;sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m),&value,4);if(g_0000000141EF6910){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910,&m);}if(m.data){using Free=void(*)(void*,void*);auto a=reinterpret_cast<void***>((char*)&g_0000000141A87F18);reinterpret_cast<Free>((*a)[4])(a,m.data);}}
