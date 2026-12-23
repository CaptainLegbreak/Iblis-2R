// Clears the pending flag, sends a "MouseLeave" input message carrying the 0x38-byte event to the UI and returns
// the UI's +0xB8 flag (false when there is no UI).
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char gap8[0xB0];bool bFlag;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern bool g_0000000141EDADCC; // 0x0000000141EDADCC
// 0x0000000140653BF0
bool sub_0000000140653BF0(const void* pEvent){g_0000000141EDADCC=false;auto action=sub_00000001400649B0("ouseLeave",0xaf64004c860229b8ull);auto target=sub_00000001400649B0("nputMessage",0xaf64044c86023084ull);Message m;m.data=nullptr;m.target=target;m.action=action;m.flag=false;sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m),pEvent,0x38);if(g_0000000141EF6910){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910,&m);}if(m.data){using Free=void(*)(void*,void*);auto a=reinterpret_cast<void***>((char*)&g_0000000141A87F18);reinterpret_cast<Free>((*a)[4])(a,m.data);}return g_0000000141EF6910?g_0000000141EF6910->bFlag:false;}
