struct IAllocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
extern void** g_0000000141C1DCD0; // 0x141C1DCD0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x14005EF70
struct Callback_1409068D0{virtual void Destroy(int);};
struct Entry_1409068D0{char prefix[16];Tagged14005F1C0 tag;char storage[32];~Entry_1409068D0(){auto p=tag.bHeap?(Callback_1409068D0*)(tag.nValue&~1ull):(Callback_1409068D0*)&tag;if(p){p->Destroy(0);sub_000000014005EF70(&tag);}}};
struct Array_1409068D0{Entry_1409068D0*data;unsigned long long count;long long capacity;};
// non-original: inferred element callable and allocator member view.
// 0x1409068D0
void sub_00000001409068D0(Array_1409068D0*a){auto first=a->data;auto last=first+a->count;for(;first!=last;++first)first->~Entry_1409068D0();if(a->capacity>=0){if(a->data)reinterpret_cast<IAllocator*>(&g_0000000141C1DCD0)->Free(a->data);a->data=nullptr;}}


