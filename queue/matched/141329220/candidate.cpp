
struct D2FileTimeStrc{unsigned int dwLowDateTime,dwHighDateTime;};
union D2LargeTimeStrc{struct{unsigned int dwLow,dwHigh;};unsigned long long qwValue;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40; // 0x0000000141D1CA40
// FILETIME epoch conversion shared with verified C02EE0/7D1A70, inlined here.
inline int NowSeconds_141329220(){D2FileTimeStrc ft;g_0000000141D1CA40(&ft);D2LargeTimeStrc time;time.dwHigh=ft.dwHighDateTime;time.dwLow=ft.dwLowDateTime;unsigned long long nanos=(time.qwValue-0x19DB1DED53E8000ULL)*100;return static_cast<int>(static_cast<long long>(nanos)/1000000000);}
#include <intrin.h>
int sub_0000000140BC4EB0(const char** ppText);   // 0x0000000140BC4EB0
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// 0x1413205C0's verified body, in the unit because link-time code generation knew which registers it leaves alone
namespace callee_1413205C0
{
struct Stats_1413205C0
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

// non-original: the barrier stands for the atomic load of the flag byte at +0x179; evidence: 0x141329220 below
// stores that same byte with a locked exchange.
inline unsigned char AtomicLoad(const unsigned char* p)
{
    const unsigned char n = *p;
    _ReadWriteBarrier();
    return n;
}

// The fold itself, over the record's four values.
inline void Accumulate(double* pAverage, double* pMin, double* pMax, double* pTotal, double dValue, int nMode)
{
    if (*pAverage == 0.0)
        *pAverage = dValue;
    else
        *pAverage = (*pAverage + dValue) * 0.5;
    if (*pMin > dValue || *pMin == 0.0)
        *pMin = dValue;
    if (dValue > *pMax)
        *pMax = dValue;
    double dTotal = *pTotal;
    if (nMode != 1)
        dValue = 1.0;
    *pTotal = dTotal + dValue;
}

// 0x00000001413205C0
static __declspec(noinline) void sub_00000001413205C0(const unsigned char* pSample, Stats_1413205C0* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, (double)AtomicLoad(pSample), nMode);
}
}
struct State_141329220{char unknown[0xAC];int time,id;char gapB4[4];char buffer[0x68];unsigned int count;char gap124[0x55];char flag;};
struct Object_141329220{void* unknown;State_141329220* state;};
// non-original: inferred byte-atomic state transition, queue update and FILETIME seconds timestamp.
// 0x0000000141329220
void sub_0000000141329220(Object_141329220* self,void* input_p){
    void* input = input_p;
 auto value=(unsigned char)sub_0000000140BC4EB0((const char**)input);_InterlockedExchange8(&self->state->flag,(char)value);
 auto state=self->state;callee_1413205C0::sub_00000001413205C0((const unsigned char*)&state->flag,(callee_1413205C0::Stats_1413205C0*)state->buffer,state->count);
 self->state->id=-1;int now=NowSeconds_141329220();self->state->time=now;
}

