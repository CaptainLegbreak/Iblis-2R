// Non-original four owned-node containers followed by a real tail subobject. Free repeats its null check after initialization can mutate the owner.
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted7D0100 definition returns HeapInit pointer, unused here.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};struct Container{char p[0x18];unsigned long long count;void* data;void Clear(){if(data){sub_00000001407D0100();if(data)((Allocator*)((char*)&allocator))->Free(data);}count=0;data=nullptr;}};struct Tail;
void sub_0000000140302170(Tail*); // 0x0000000140302170
struct Owner{Container a,b,c,d;char tail[8];};
// 0x0000000140301140
void sub_0000000140301140(Owner* owner){owner->a.Clear();owner->b.Clear();owner->c.Clear();owner->d.Clear();sub_0000000140302170((Tail*)owner->tail);}
