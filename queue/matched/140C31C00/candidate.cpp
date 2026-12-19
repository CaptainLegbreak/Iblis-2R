#include <chrono>
union _LARGE_INTEGER{long long QuadPart;};extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
using FrequencyGetter=long long(*)();
extern FrequencyGetter g_0000000141D1CA38; // 0x141D1CA38
void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x140BD1C10
struct State_140C31C00{virtual void Slot0();virtual void Resolve(void*);int state;char pad[12];unsigned long long stamp;char gap[8];int count;};
using Nanoseconds_140C31C00=std::chrono::duration<unsigned long long,std::nano>;
// non-original: inferred network-state fields; chrono duration preserves quotient/remainder timing construction.
// 0x140C31C00
int sub_0000000140C31C00(State_140C31C00*s,void*artifact){if(artifact)s->Resolve(artifact);else sub_0000000140BD1C10("\"NetworkStateObject\"",4,"<>",0,"NULL State Artifact passed into ResolveDependencies");if(s->state==2){_LARGE_INTEGER counter;QueryPerformanceCounter(&counter);unsigned long long n=counter.QuadPart,f=g_0000000141D1CA38();s->count=0;auto time=Nanoseconds_140C31C00(n/f*1000000000)+Nanoseconds_140C31C00(n%f*1000000000/f);s->stamp=time.count();}return s->state;}

