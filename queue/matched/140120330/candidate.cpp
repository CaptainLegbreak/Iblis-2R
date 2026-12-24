struct Manager;
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct TaggedSlot14007E4D0{unsigned long long nValue;};
void sub_000000014007E4D0(TaggedSlot14007E4D0*); // 0x000000014007E4D0
struct SmallCallback_140120330{TaggedSlot14007E4D0 tag;char buffer[32];SmallCallback_140120330():tag{1}{}~SmallCallback_140120330(){sub_000000014007E4D0(&tag);}};
extern const char g_000000014162CCD8[]; // 0x000000014162CCD8
// non-original: inferred event-value and32-byte callable-storage interface preserves the observed constructor/destructor frame.
struct Argument_140120330{const void*vtbl;unsigned type;unsigned long long mask;SmallCallback_140120330 callback;Argument_140120330():vtbl(g_000000014162CCD8),type(13),mask(0x7fffffffffffffffULL){}~Argument_140120330(){vtbl=g_000000014162CCD8;}};
struct Signal_140120330;
void sub_0000000140BA8100(Signal_140120330*,Argument_140120330*); // 0x0000000140BA8100
struct EventState_140120330{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Activate();};
extern char g_0000000141935890; // 0x0000000141935890
extern unsigned char g_0000000141C79061; // 0x0000000141C79061
extern int g_0000000141C79064; // 0x0000000141C79064
extern int g_0000000141C7906C; // 0x0000000141C7906C
// 0x0000000140120330
void sub_0000000140120330(){Argument_140120330 value;auto m=((Manager*)sub_0000000140B8B7B0());sub_0000000140BA8100(reinterpret_cast<Signal_140120330*>(reinterpret_cast<char*>(m)+0x544FC0),&value);reinterpret_cast<EventState_140120330*>(&g_0000000141935890)->Activate();g_0000000141C79061=true;g_0000000141C79064=0;g_0000000141C7906C=0;}
