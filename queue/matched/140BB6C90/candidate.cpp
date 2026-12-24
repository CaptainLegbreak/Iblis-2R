#include <chrono>
union _LARGE_INTEGER{long long QuadPart;};extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
using FrequencyGetter=long long(*)();
extern FrequencyGetter g_0000000141C2D860; // 0x141C2D860
void sub_0000000140B57020(const char*,int,const char*,int,const char*,...); // 0x140B57020
struct State_140BB6C90{virtual void Slot0();virtual void Resolve(void*);int state;char pad[12];unsigned long long stamp;char gap[8];int count;};
using Nanoseconds_140BB6C90=std::chrono::duration<unsigned long long,std::nano>;
// non-original: inferred network-state fields; chrono duration preserves quotient/remainder timing construction.
// 0x140BB6C90
int sub_0000000140BB6C90(State_140BB6C90*s,void*artifact){if(artifact)s->Resolve(artifact);else sub_0000000140B57020("\"NetworkStateObject\"",4,"<>",0,"NULL State Artifact passed into ResolveDependencies");if(s->state==2){_LARGE_INTEGER counter;QueryPerformanceCounter(&counter);unsigned long long n=counter.QuadPart,f=g_0000000141C2D860();s->count=0;auto time=Nanoseconds_140BB6C90(n/f*1000000000)+Nanoseconds_140BB6C90(n%f*1000000000/f);s->stamp=time.count();}return s->state;}

