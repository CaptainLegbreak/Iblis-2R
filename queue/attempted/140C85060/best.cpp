union _LARGE_INTEGER{long long QuadPart;};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
using sub_0000000141D1CA38_Fn=long long(*)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38; // 0x0000000141D1CA38
struct Owner_140C8A040;struct Slot_140C8A040;struct Owner_140C825D0;struct Message_140C825D0;
Slot_140C8A040* sub_0000000140C8A040(Owner_140C8A040*); // 0x0000000140C8A040
Message_140C825D0* sub_0000000140C825D0(Owner_140C825D0*); // 0x0000000140C825D0
char* sub_0000000140C84210(); // 0x0000000140C84210
struct Timer{char gap[0x30];unsigned long long last;};struct TimeMessage{char gap[0x10];unsigned bits,pad;char unknown18[0x18];long long duration;};
inline unsigned long long ReadNanoseconds(){_LARGE_INTEGER count;QueryPerformanceCounter(&count);auto ticks=static_cast<unsigned long long>(count.QuadPart);auto frequency=static_cast<unsigned long long>(g_0000000141D1CA38());return ticks/frequency*1000000000+ticks%frequency*1000000000/frequency;}
// Non-original actual timer/message field views; canonical QPC frequency delegate andmessageaccessors.
// 0x0000000140C85060
void sub_0000000140C85060(Timer*self){auto now=ReadNanoseconds();long long elapsed=static_cast<long long>(now-self->last)/1000000;auto context=sub_0000000140C84210();auto slot=sub_0000000140C8A040(reinterpret_cast<Owner_140C8A040*>(context+0xee8));auto message=reinterpret_cast<TimeMessage*>(sub_0000000140C825D0(reinterpret_cast<Owner_140C825D0*>(slot)));message->bits|=8;message->duration=elapsed;self->last=now;}



