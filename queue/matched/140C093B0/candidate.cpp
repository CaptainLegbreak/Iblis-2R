using FrequencyGetter=long long(*)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int QueryPerformanceCounter(long long*);
struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0(); // 0x0000000140C088E0
struct Child_1406A9EE0{char prefix[0x10];unsigned flags;unsigned pad14;unsigned long long timestamp;};
struct Message_1406A9EE0{char prefix[0x10];unsigned nHasBits;unsigned pad14;Child_1406A9EE0* pChild;};
Child_1406A9EE0* sub_00000001406A9EE0(Message_1406A9EE0*); // 0x00000001406A9EE0
Message_1406A9EE0* sub_0000000140064450(void*); // 0x0000000140064450
extern int g_0000000141D265A0; // 0x0000000141D265A0
extern int g_0000000141D26560; // 0x0000000141D26560
struct Timer{unsigned long long begin;char gap8[8];unsigned long long last;};
inline void SetFirst(Message_1406A9EE0* p,int value){p->nHasBits|=0x2000;*reinterpret_cast<int*>(reinterpret_cast<char*>(p)+0x80)=value;}
inline void SetSecond(Message_1406A9EE0* p,int value){p->nHasBits|=0x4000;*reinterpret_cast<int*>(reinterpret_cast<char*>(p)+0x84)=value;}
inline void SetTimestamp(Child_1406A9EE0* child,unsigned long long value){child->flags|=1;child->timestamp=value;}
// 0x0000000140C093B0
unsigned long long sub_0000000140C093B0(Timer* self){long long counter;QueryPerformanceCounter(&counter);unsigned long long value=static_cast<unsigned long long>(counter);unsigned long long frequency=g_0000000141C2D860();self->begin=1000000000ull*(value/frequency)+1000000000ull*(value%frequency)/frequency;auto manager=sub_0000000140C088E0();auto message=sub_0000000140064450(reinterpret_cast<char*>(manager)+0x338);SetFirst(message,g_0000000141D265A0);SetSecond(message,g_0000000141D26560);auto child=sub_00000001406A9EE0(message);SetTimestamp(child,self->begin);self->last=self->begin;return self->last;}

