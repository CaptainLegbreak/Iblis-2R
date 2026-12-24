struct Widget;
struct QuestPanel_140C7F420;
void sub_0000000140C7F420(QuestPanel_140C7F420* pPanel);   // 0x0000000140C7F420
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;Message(unsigned long long t,unsigned long long a){data=nullptr;target=t;action=a;}};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// non-original: folded first-byte FNV seeds and explicit actual virtual dispatch/free slots preserve observed message carrier.
// 0x0000000140C7F6D0
void sub_0000000140C7F6D0(Widget*self){sub_0000000140C7F420((QuestPanel_140C7F420*)self);auto action=sub_000000014005FAB0("electQuest",0xAF640E4C86024182ull);auto target=sub_000000014005FAB0("uestLogPanelMessage",0xAF640C4C86023E1Cull);Message message(target,action);int value=-1;message.flag=false;sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&message),&value,4);if(g_0000000141E076A8){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8,&message);}if(message.data){using Free=void(*)(void*,void*);auto allocator=reinterpret_cast<void***>((char*)&g_0000000141998D18);reinterpret_cast<Free>((*allocator)[4])(allocator,message.data);}}



