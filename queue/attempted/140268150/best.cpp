struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer268150 {void* data;unsigned long long size,capacity;__forceinline ~Buffer268150(){if(!(capacity&0x8000000000000000ULL)){auto p=data;sub_0000000140BB4BD0()->Free(p);}}};
extern void* g_00000001417282C8[]; // 0x00000001417282C8
// Non-original callable prefix model, verified vtable/capture identity by the matched virtual-copy body 26A2A0.
struct Callable268150 {void** vtable;Buffer268150* capture;};
void sub_00000001402492B0(unsigned char,void*,void*,void*,void*,unsigned long long,Callable268150*); // 0x00000001402492B0
void sub_0000000140269010(void*,Buffer268150*); // 0x0000000140269010
// 0x0000000140268150
void* sub_0000000140268150(void* out,unsigned char version,void* source,void* a,void* b,void* c){
 Buffer268150 buffer;buffer.data=0;buffer.size=0;buffer.capacity=0;Callable268150 callable={g_00000001417282C8,&buffer};sub_00000001402492B0(version,source,b,c,a,0x1C0,&callable);sub_0000000140269010(out,&buffer);return out;
}


