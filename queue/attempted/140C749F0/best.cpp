#include <new>
struct IAllocator{void**table;};struct DefaultAllocator:IAllocator{};extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern const char g_00000001417320E0[]; // 0x00000001417320E0
void sub_0000000140C21DF0(void*,int); // 0x0000000140C21DF0
struct Event{const void*table;int kind;void*a,*b,*c;unsigned count;void*d;Event(int k):table(g_00000001417320E0),kind(k),a(nullptr),b(nullptr),c(nullptr),count(0),d(nullptr){}};
struct Owner{char gap[0x40];Event*event;bool active;};
// non-original: explicit physical allocator and destructor vtable entries preserve observed interfaces; actual56B event defaults are explicit.
// 0x0000000140C749F0
void sub_0000000140C749F0(Owner*self,void*state){self->active=true;sub_0000000140C21DF0(state,2);auto allocator=g_0000000141F2E780;if(!allocator){g_0000000141F2E6B8.table=reinterpret_cast<void**>(const_cast<char*>(g_0000000141788AB8));allocator=&g_0000000141F2E6B8;g_0000000141F2E780=allocator;}using Allocate=void*(*)(IAllocator*,unsigned long long,unsigned long long);auto p=static_cast<Event*>(reinterpret_cast<Allocate>(allocator->table[1])(allocator,sizeof(Event),16));if(p)p=new(p)Event(9);auto old=self->event;self->event=p;if(old){using Destroy=void(*)(Event*,int);reinterpret_cast<Destroy>((*reinterpret_cast<void***>(old))[0])(old,1);}}


