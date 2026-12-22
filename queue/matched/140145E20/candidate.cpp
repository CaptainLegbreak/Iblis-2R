struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct TaggedSlot14008DC40{unsigned long long nValue;};
void sub_000000014008DC40(TaggedSlot14008DC40*); // 0x000000014008DC40
struct SmallCallback_140145E20{TaggedSlot14008DC40 tag;char buffer[32];SmallCallback_140145E20():tag{1}{}~SmallCallback_140145E20(){sub_000000014008DC40(&tag);}};
extern const char g_0000000141718CA8[]; // 0x0000000141718CA8
// non-original: inferred event-value and32-byte callable-storage interface preserves the observed constructor/destructor frame.
struct Argument_140145E20{const void*vtbl;unsigned type;unsigned long long mask;SmallCallback_140145E20 callback;Argument_140145E20():vtbl(g_0000000141718CA8),type(13),mask(0x7fffffffffffffffULL){}~Argument_140145E20(){vtbl=g_0000000141718CA8;}};
struct Signal_140145E20;
void sub_0000000140C22DD0(Signal_140145E20*,Argument_140145E20*); // 0x0000000140C22DD0
struct EventState_140145E20{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Activate();};
extern char g_0000000141A24A90; // 0x0000000141A24A90
extern unsigned char g_0000000141D6826D; // 0x0000000141D6826D
extern int g_0000000141D68288; // 0x0000000141D68288
extern int g_0000000141D68298; // 0x0000000141D68298
// 0x0000000140145E20
void sub_0000000140145E20(){Argument_140145E20 value;auto m=((Manager*)sub_0000000140C062C0());sub_0000000140C22DD0(reinterpret_cast<Signal_140145E20*>(reinterpret_cast<char*>(m)+0x545490),&value);reinterpret_cast<EventState_140145E20*>(&g_0000000141A24A90)->Activate();g_0000000141D6826D=true;g_0000000141D68288=0;g_0000000141D68298=0;}
