union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Callable_140A2A2B0{virtual void Destroy(int);virtual void Finish();};
struct Allocator_140A2A2B0{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Owner_140A2A2B0{char pad[16];Allocator_140A2A2B0*a;};struct Item_140A2A2B0{char pad[0x38];Tagged14005F1C0 tag;};
inline Callable_140A2A2B0* Get_140A2A2B0(Tagged14005F1C0*t){return t->bHeap?reinterpret_cast<Callable_140A2A2B0*>(t->nValue&~1ull):reinterpret_cast<Callable_140A2A2B0*>(t);}
// 0x0000000140A2A2B0
void sub_0000000140A2A2B0(Owner_140A2A2B0*o,Item_140A2A2B0*p){if(p){if(Get_140A2A2B0(&p->tag))Get_140A2A2B0(&p->tag)->Finish();auto a=o->a;if(auto f=Get_140A2A2B0(&p->tag)){f->Destroy(0);sub_000000014005F1C0(&p->tag);}a->Free(p);}}
