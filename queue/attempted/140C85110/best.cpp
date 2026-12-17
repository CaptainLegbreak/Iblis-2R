union _LARGE_INTEGER{long long QuadPart;};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
using sub_0000000141D1CA38_Fn=long long(*)();
extern sub_0000000141D1CA38_Fn g_0000000141D1CA38; // 0x0000000141D1CA38
struct Owner_140085920;struct Element140C89D70;struct Owner_1400787B0;struct Msg_1400787B0;
Element140C89D70* sub_0000000140085920(Owner_140085920*); // 0x0000000140085920
Msg_1400787B0* sub_00000001400787B0(Owner_1400787B0*); // 0x00000001400787B0
char* sub_0000000140C84210(); // 0x0000000140C84210
struct Timer{char gap[0x28];unsigned long long last;};struct TimeMessage{char gap[0x10];unsigned bits,pad;char unknown18[0x10];long long duration;};
inline unsigned long long ReadNanoseconds(){_LARGE_INTEGER count;QueryPerformanceCounter(&count);auto ticks=static_cast<unsigned long long>(count.QuadPart);auto frequency=static_cast<unsigned long long>(g_0000000141D1CA38());return ticks/frequency*1000000000+ticks%frequency*1000000000/frequency;}
// Non-original actual timer/message field views; canonical QPC frequency delegate andmessageaccessors.
// 0x0000000140C85110
void sub_0000000140C85110(Timer*self){auto now=ReadNanoseconds();long long elapsed=static_cast<long long>(now-self->last)/1000000;auto context=sub_0000000140C84210();auto slot=sub_0000000140085920(reinterpret_cast<Owner_140085920*>(context+0xf90));auto message=reinterpret_cast<TimeMessage*>(sub_00000001400787B0(reinterpret_cast<Owner_1400787B0*>(slot)));message->bits|=16;message->duration=elapsed;self->last=now;}



