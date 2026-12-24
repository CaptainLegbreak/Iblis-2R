struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
void sub_0000000140775140(); // 0x0000000140775140
struct IAllocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
inline IAllocator* GetAllocator_13A7D40(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=(IAllocator*)&g_DefaultAllocator;}return g_pAllocator;}
struct Object_13A7D40{virtual void Destroy(int);};
// Non-original observed allocation prefix, with tagged inline/heap object and two owned blocks.
struct Record_13A7D40{void* data;unsigned long long size;long long capacity;char inlineStorage[16];Tagged14005F1C0 tagged;char pad30[32];void* block50;void* block58;};
// Releases a nullable record and its embedded resources.
// 0x0000000141319000
void sub_0000000141319000(Record_13A7D40** owner){Record_13A7D40* p=*owner;if(!p)return;if(p->block50){reinterpret_cast<void(*)(void*)>(sub_0000000140775140)(p->block50);p->block50=0;}if(p->block58){reinterpret_cast<void(*)(void*)>(sub_0000000140775140)(p->block58);p->block58=0;}Object_13A7D40* object=(Object_13A7D40*)(p->tagged.bHeap?p->tagged.nValue&~1ull:(unsigned long long)&p->tagged);if(object){object->Destroy(0);sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(&p->tagged));}if(p->capacity>=0){void* data=p->data;sub_0000000140B3AC60()->Free(data);}GetAllocator_13A7D40()->Free(p);}

