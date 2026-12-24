extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
using U64=unsigned long long;
U64 sub_000000014005FAB0(const char*,U64); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,U64); // 0x00000001405E7EA0
void sub_00000001406060E0();   // 0x00000001406060E0
struct Table_1670A0;
void sub_0000000140138BC0(Table_1670A0*p,unsigned long long key);   // 0x0000000140138BC0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct Message{U64 target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct DownloadPanel_140C6BA70
{
    char pad000[8];
    const char* szName;                     // 0x08
    char pad010[0x160 - 0x10];
    void* p160;                             // 0x160

    void Close();
};

// 0x0000000140C6BA70
void DownloadPanel_140C6BA70::Close()
{
    p160 = nullptr;
    sub_00000001406060E0();
    sub_0000000140138BC0((Table_1670A0*)g_0000000141E076B0, 0x51f42adb06de3bb9ull);
    auto action=sub_000000014005FAB0("nloadPanel",0xaf64084c86023750ull);
    auto target=sub_000000014005FAB0("anelManager",0xaf640d4c86023fcfull);
    Message m;m.data=nullptr;m.flag=true;m.target=target;m.action=action;
    if(szName){sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m),szName,strlen(szName)+1);m.flag=true;}
    if(g_0000000141E076A8){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8,&m);}
    if(m.data){using Free=void(*)(void*,void*);auto a=reinterpret_cast<void***>((char*)&g_0000000141998D18);reinterpret_cast<Free>((*a)[4])(a,m.data);}
}
