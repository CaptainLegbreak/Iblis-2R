extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
using U64=unsigned long long;
U64 sub_00000001400649B0(const char*,U64); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,U64); // 0x00000001406577E0
void sub_0000000140675990();   // 0x0000000140675990
struct Table_1670A0;
void sub_00000001401670A0(Table_1670A0*p,unsigned long long key);   // 0x00000001401670A0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
struct Message{U64 target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct DownloadPanel_140CEC580
{
    char pad000[8];
    const char* szName;                     // 0x08
    char pad010[0x160 - 0x10];
    void* p160;                             // 0x160

    void Close();
};

// 0x0000000140CEC580
void DownloadPanel_140CEC580::Close()
{
    p160 = nullptr;
    sub_0000000140675990();
    sub_00000001401670A0((Table_1670A0*)g_0000000141EF6918, 0x51f42adb06de3bb9ull);
    auto action=sub_00000001400649B0("nloadPanel",0xaf64084c86023750ull);
    auto target=sub_00000001400649B0("anelManager",0xaf640d4c86023fcfull);
    Message m;m.data=nullptr;m.flag=true;m.target=target;m.action=action;
    if(szName){sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m),szName,strlen(szName)+1);m.flag=true;}
    if(g_0000000141EF6910){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910,&m);}
    if(m.data){using Free=void(*)(void*,void*);auto a=reinterpret_cast<void***>((char*)&g_0000000141A87F18);reinterpret_cast<Free>((*a)[4])(a,m.data);}
}
