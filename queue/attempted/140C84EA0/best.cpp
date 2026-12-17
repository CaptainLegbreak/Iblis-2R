union _LARGE_INTEGER{long long QuadPart;};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
using sub_0000000141D1CA38_Fn=long long(*)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38; // 0x0000000141D1CA38
struct Owner_140085B40;struct Element140C89D70;struct Message_140078720;struct Sub_140078720;
Element140C89D70* sub_0000000140085B40(Owner_140085B40*); // 0x0000000140085B40
Sub_140078720* sub_0000000140078720(Message_140078720*); // 0x0000000140078720
char* sub_0000000140C84210(); // 0x0000000140C84210
struct Timer{char gap[0x20];unsigned long long last;};struct TimeMessage{char gap[0x10];unsigned bits,pad;long long duration;};
inline unsigned long long ReadNanoseconds(){_LARGE_INTEGER count;QueryPerformanceCounter(&count);auto ticks=static_cast<unsigned long long>(count.QuadPart);auto frequency=static_cast<unsigned long long>(g_0000000141D1CA38());return ticks/frequency*1000000000+ticks%frequency*1000000000/frequency;}
// Non-original actual timer/message field views; canonical QPC frequency delegate andmessageaccessors.
// 0x0000000140C84EA0
void sub_0000000140C84EA0(Timer*self){auto now=ReadNanoseconds();long long elapsed=static_cast<long long>(now-self->last)/1000000;auto context=sub_0000000140C84210();auto slot=sub_0000000140085B40(reinterpret_cast<Owner_140085B40*>(context+0x9b0));auto message=reinterpret_cast<TimeMessage*>(sub_0000000140078720(reinterpret_cast<Message_140078720*>(slot)));message->bits|=1;message->duration=elapsed;self->last=now;}


