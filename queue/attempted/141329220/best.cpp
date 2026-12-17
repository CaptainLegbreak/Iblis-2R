
struct D2FileTimeStrc{unsigned int dwLowDateTime,dwHighDateTime;};
union D2LargeTimeStrc{struct{unsigned int dwLow,dwHigh;};unsigned long long qwValue;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40; // 0x0000000141D1CA40
// FILETIME epoch conversion shared with verified C02EE0/7D1A70, inlined here.
inline int NowSeconds_141329220(){D2FileTimeStrc ft;g_0000000141D1CA40(&ft);D2LargeTimeStrc time;time.dwHigh=ft.dwHighDateTime;time.dwLow=ft.dwLowDateTime;unsigned long long nanos=(time.qwValue-0x19DB1DED53E8000ULL)*100;return static_cast<int>(static_cast<long long>(nanos)/1000000000);}
#include <intrin.h>
unsigned char sub_0000000140BC4EB0(void*); // 0x0000000140BC4EB0
void sub_00000001413205C0(volatile char*,void*,unsigned int); // 0x00000001413205C0
struct State_141329220{char unknown[0xAC];int time,id;char gapB4[4];char buffer[0x68];unsigned int count;char gap124[0x55];volatile char flag;};
struct Object_141329220{void* unknown;State_141329220* state;};
// non-original: inferred byte-atomic state transition, queue update and FILETIME seconds timestamp.
// 0x0000000141329220
void sub_0000000141329220(Object_141329220* self,void* input){
 auto value=sub_0000000140BC4EB0(input);_InterlockedExchange8(&self->state->flag,(char)value);
 auto state=self->state;sub_00000001413205C0(&state->flag,state->buffer,state->count);
 self->state->id=-1;int now=NowSeconds_141329220();self->state->time=now;
}

