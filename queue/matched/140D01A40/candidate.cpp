struct Widget;
struct QuestPanel_140D01790;
void sub_0000000140D01790(QuestPanel_140D01790* pPanel);   // 0x0000000140D01790
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;Message(unsigned long long t,unsigned long long a){data=nullptr;target=t;action=a;}};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// non-original: folded first-byte FNV seeds and explicit actual virtual dispatch/free slots preserve observed message carrier.
// 0x0000000140D01A40
void sub_0000000140D01A40(Widget*self){sub_0000000140D01790((QuestPanel_140D01790*)self);auto action=sub_00000001400649B0("electQuest",0xAF640E4C86024182ull);auto target=sub_00000001400649B0("uestLogPanelMessage",0xAF640C4C86023E1Cull);Message message(target,action);int value=-1;message.flag=false;sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&message),&value,4);if(g_0000000141EF6910){using Dispatch=void(*)(UI*,Message*);reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910,&message);}if(message.data){using Free=void(*)(void*,void*);auto allocator=reinterpret_cast<void***>((char*)&g_0000000141A87F18);reinterpret_cast<Free>((*allocator)[4])(allocator,message.data);}}



