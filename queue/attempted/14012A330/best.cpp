using U64=unsigned long long;
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,U64); // 0x00000001405E7EA0
struct UI{void**table;char gap8[0xb0];bool consumed;};
extern UI*g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141998D18[]; // 0x0000000141998D18
extern unsigned g_0000000141DEBB28; // 0x0000000141DEBB28
extern char g_0000000141DCF25F; // 0x0000000141DCF25F
struct Binding{void(*down)();void(*up)();bool repeat,allowed,pressed;};
extern Binding g_00000001418A2300[]; // 0x00000001418A2300
struct Message{U64 target,action;void*data;bool flag;Message(const unsigned*source,const char*actionText){auto actionValue=sub_000000014005FAB0(actionText,0xaf63ff4c86022805ull);auto targetValue=HashName("InputMessage");data=nullptr;target=targetValue;action=actionValue;flag=false;sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this),source,4);}UI* Finish(){auto ui=g_0000000141E076A8;if(ui){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(ui->table[4])(ui,this);ui=g_0000000141E076A8;}if(data){using Free=void(*)(void*,void*);auto allocator=reinterpret_cast<void***>(g_0000000141998D18);reinterpret_cast<Free>((*allocator)[4])(allocator,data);ui=g_0000000141E076A8;}return ui;}};
// non-original: Message::Finish groups actual dispatch and owned-data cleanup, returning the current UI snapshot after each real external call.
// non-original: physical event virtualslot and packed binding prefix views preserve observed data-bearing object layouts.
// 0x000000014012A330
bool sub_000000014012A330(const unsigned*key,void*,bool manual){if(g_0000000141DEBB28==2&&!g_00000001418A2300[*key].allowed)return false;UI*ui;{Message message(key,"indingDown");ui=message.Finish();}if(ui&&ui->consumed){g_00000001418A2300[*key].pressed=true;return true;}if(g_00000001418A2300[*key].down&&(g_00000001418A2300[*key].repeat||manual||!g_0000000141DCF25F)){g_00000001418A2300[*key].pressed=true;g_00000001418A2300[*key].down();return true;}return false;}
