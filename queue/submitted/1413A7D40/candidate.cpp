struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
void sub_00000001407E6260(); // 0x00000001407E6260
struct IAllocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator_13A7D40(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct Object_13A7D40{virtual void Destroy(int);};
// Non-original observed allocation prefix, with tagged inline/heap object and two owned blocks.
struct Record_13A7D40{void* data;unsigned long long size;long long capacity;char inlineStorage[16];Tagged14005F1C0 tagged;char pad30[32];void* block50;void* block58;};
// Releases a nullable record and its embedded resources.
// 0x00000001413A7D40
void sub_00000001413A7D40(Record_13A7D40** owner){Record_13A7D40* p=*owner;if(!p)return;if(p->block50){reinterpret_cast<void(*)(void*)>(sub_00000001407E6260)(p->block50);p->block50=0;}if(p->block58){reinterpret_cast<void(*)(void*)>(sub_00000001407E6260)(p->block58);p->block58=0;}Object_13A7D40* object=(Object_13A7D40*)(p->tagged.bHeap?p->tagged.nValue&~1ull:(unsigned long long)&p->tagged);if(object){object->Destroy(0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(&p->tagged));}if(p->capacity>=0){void* data=p->data;sub_0000000140BB4BD0()->Free(data);}GetAllocator_13A7D40()->Free(p);}

