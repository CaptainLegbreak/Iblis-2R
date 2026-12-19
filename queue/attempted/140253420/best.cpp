// StatList allocator: primary StatsEx.cpp575 +complete source-known callers2CD720/379F40.
// non-original: physical modernD0 record/lifetime model. Actual copy253680 and destructor2535D0
// establish array30 and two40B callable fields80/A8; no original class identity asserted.
using size_t=unsigned long long;
inline void*operator new(size_t,void*p)noexcept{return p;}
extern "C" void*memset(void*,int,size_t);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Owner;
void sub_00000001402535D0(Owner*); // 0x00000001402535D0
// iblis: differs completeD0 physical source view of the same destructor input, including real callable members.
struct Array{void*data;size_t count=0,capacity=0;};
struct Bounds{float x=0,y=0,width=0,height=0;double extra=0;};
struct Callable{size_t tag=1;size_t payload[4];};
struct Owner{
 void*unit;int a,b,c,d,e,f,g;union{int h;float timeout;};int i,j;
 Array stats;Bounds bounds;int field60=0;size_t f68=0,f70=0,f78=0;Callable first,second;
 Owner&operator=(const Owner&); // 0x0000000140253680
 ~Owner(){sub_00000001402535D0(this);}
};
struct Pool;
extern Pool g_0000000141E14C80; // 0x0000000141E14C80
extern void*g_0000000141E14D18; // 0x0000000141E14D18
// Fixed-pool allocation is an unchanged opaque ordinary allocator role established by this source-known wrapper.
Owner*sub_0000000140BC8000(Pool*); // 0x0000000140BC8000
// Source stat-list allocation retains all four actual incoming fields; modern timeout is stored asfloat24.
// 0x0000000140253420
Owner*sub_0000000140253420(int flags,int timeout,int type,unsigned id){
 AcquireSRWLockExclusive(&g_0000000141E14D18);
 void*raw=sub_0000000140BC8000(&g_0000000141E14C80);
 ReleaseSRWLockExclusive(&g_0000000141E14D18);
 memset(raw,0,sizeof(Owner));
 Owner*p=new(raw)Owner;
 *p=Owner{};
 p->a=type;p->b=(int)id;p->f=flags;p->c=-1;p->d=-1;p->e=-1;p->timeout=(float)timeout;
 return p;
}

