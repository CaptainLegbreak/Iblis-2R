struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern void** g_0000000141D0CEA0; // 0x141D0CEA0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x14005F1C0
struct Callback_1409792A0{virtual void Destroy(int);};
struct Entry_1409792A0{char prefix[16];Tagged14005F1C0 tag;char storage[32];~Entry_1409792A0(){auto p=tag.bHeap?(Callback_1409792A0*)(tag.nValue&~1ull):(Callback_1409792A0*)&tag;if(p){p->Destroy(0);sub_000000014005F1C0(&tag);}}};
struct Array_1409792A0{Entry_1409792A0*data;unsigned long long count;long long capacity;};
// non-original: inferred element callable and allocator member view.
// 0x1409792A0
void sub_00000001409792A0(Array_1409792A0*a){auto first=a->data;auto last=first+a->count;for(;first!=last;++first)first->~Entry_1409792A0();if(a->capacity>=0){if(a->data)reinterpret_cast<IAllocator*>(&g_0000000141D0CEA0)->Free(a->data);a->data=nullptr;}}


