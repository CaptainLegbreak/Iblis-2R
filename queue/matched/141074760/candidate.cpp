struct sub_0000000140064930_Object{virtual void Destroy(int);};
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
void sub_0000000140A02FE0(void*); // 0x0000000140A02FE0
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
extern void* g_00000001416DE3E8[]; // 0x00000001416DE3E8
extern char g_00000001416F4D10[];   // 0x00000001416F4D10
struct Nested_141074760;
struct Deletable_00000001411A7570;
extern Deletable_00000001411A7570* BlockPlayerRequest_default_instance_; // 0x0000000141D20DC0
struct Owned_141074760{virtual void Destroy(unsigned);};
// non-original: volatile vtable views and branch-local nested-vtable stores retain observed base destruction phases and comparison flags.
struct Base_141074760{const void*volatile pVtbl;~Base_141074760(){pVtbl=g_000000014167F0C8;}};
struct Unknown_141074760{void*p;~Unknown_141074760(){sub_0000000140A02FE0(this);}};
struct Outer_141074760:Base_141074760{Unknown_141074760 unknown;char pad10[16];~Outer_141074760(){pVtbl=g_00000001416DE3E8;}};
struct Nested_141074760:Base_141074760{Unknown_141074760 unknown;char pad10[8];Owned_141074760*owned;~Nested_141074760(){if(static_cast<const void*>(this)!=static_cast<const void*>(BlockPlayerRequest_default_instance_)){pVtbl=g_00000001416F4D10;if(owned)owned->Destroy(1);}else pVtbl=g_00000001416F4D10;}};
struct Callback_141074760{Tagged14005F1C0 tag;~Callback_141074760(){auto p=tag.bHeap?reinterpret_cast<sub_0000000140064930_Object*>(tag.nValue&~1ull):reinterpret_cast<sub_0000000140064930_Object*>(&tag);if(p){p->Destroy(0);sub_000000014005EF70(&tag);}}};
struct Root_141074760:Outer_141074760{Nested_141074760 nested;Callback_141074760 callback;~Root_141074760();};
// 0x0000000141074760
Root_141074760::~Root_141074760(){}
