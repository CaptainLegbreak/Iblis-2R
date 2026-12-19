using FrequencyGetter=long long(*)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int QueryPerformanceCounter(long long*);
struct Manager_C84210;
Manager_C84210* sub_0000000140C84210(); // 0x0000000140C84210
struct Child_140719BE0{char prefix[0x10];unsigned flags;unsigned pad14;unsigned long long timestamp;};
struct Message_140719BE0{char prefix[0x10];unsigned nHasBits;unsigned pad14;Child_140719BE0* pChild;};
Child_140719BE0* sub_0000000140719BE0(Message_140719BE0*); // 0x0000000140719BE0
Message_140719BE0* sub_00000001400699A0(void*); // 0x00000001400699A0
extern int g_0000000141E15820; // 0x0000000141E15820
extern int g_0000000141E157E0; // 0x0000000141E157E0
struct Timer{unsigned long long begin;char gap8[8];unsigned long long last;};
inline void SetFirst(Message_140719BE0* p,int value){p->nHasBits|=0x2000;*reinterpret_cast<int*>(reinterpret_cast<char*>(p)+0x80)=value;}
inline void SetSecond(Message_140719BE0* p,int value){p->nHasBits|=0x4000;*reinterpret_cast<int*>(reinterpret_cast<char*>(p)+0x84)=value;}
inline void SetTimestamp(Child_140719BE0* child,unsigned long long value){child->flags|=1;child->timestamp=value;}
// 0x0000000140C84CE0
unsigned long long sub_0000000140C84CE0(Timer* self){long long counter;QueryPerformanceCounter(&counter);unsigned long long value=static_cast<unsigned long long>(counter);unsigned long long frequency=g_0000000141D1CA38();self->begin=1000000000ull*(value/frequency)+1000000000ull*(value%frequency)/frequency;auto manager=sub_0000000140C84210();auto message=sub_00000001400699A0(reinterpret_cast<char*>(manager)+0x338);SetFirst(message,g_0000000141E15820);SetSecond(message,g_0000000141E157E0);auto child=sub_0000000140719BE0(message);SetTimestamp(child,self->begin);self->last=self->begin;return self->last;}

