struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct TaggedBuffer{union{unsigned long long allocator;struct{unsigned long long notOwned:1;unsigned long long address:63;};};void*data;unsigned long long size,capacity;~TaggedBuffer(){if(!notOwned)reinterpret_cast<Allocator*>(allocator&~1ull)->Free(data);}};
struct Record{TaggedBuffer a,b,c,d;unsigned long long unknown80,unknown88;Allocator*allocator;void*data;unsigned long long last;~Record(){allocator->Free(data);}};
// Non-original four tagged-buffer members plusfinal allocatorbuffer, canonical168Bstride and32Btaggedcarriers.
// 0x0000000140B492A0
void sub_0000000140B492A0(Record*first,unsigned count){unsigned long long remaining=count;if(remaining){do{first->~Record();++first;}while(--remaining);}}


