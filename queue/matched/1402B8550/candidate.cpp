// Non-original four owned-node containers followed by a real tail subobject. Free repeats its null check after initialization can mutate the owner.
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted7D0100 definition returns HeapInit pointer, unused here.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Allocator{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};struct Container{char p[0x18];unsigned long long count;void* data;void Clear(){if(data){sub_000000014075F1C0();if(data)((Allocator*)((char*)&allocator))->Free(data);}count=0;data=nullptr;}};struct Tail;
void sub_00000001402B9580(Tail*); // 0x00000001402B9580
struct Owner{Container a,b,c,d;char tail[8];};
// 0x00000001402B8550
void sub_00000001402B8550(Owner* owner){owner->a.Clear();owner->b.Clear();owner->c.Clear();owner->d.Clear();sub_00000001402B9580((Tail*)owner->tail);}
