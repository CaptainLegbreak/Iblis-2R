struct sub_0000000140064930_Object{virtual void Destroy(int);};
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
void sub_0000000140A02FE0(void*); // 0x0000000140A02FE0
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
extern void* g_00000001416DE3E8[]; // 0x00000001416DE3E8
extern char g_00000001416F4A18[];   // 0x00000001416F4A18
struct Nested_141074A00;
struct Deletable_00000001411A7570;
extern Deletable_00000001411A7570* UnblockPlayerRequest_default_instance_; // 0x0000000141D20DD8
struct Owned_141074A00{virtual void Destroy(unsigned);};
// non-original: volatile vtable views and branch-local nested-vtable stores retain observed base destruction phases and comparison flags.
struct Base_141074A00{const void*volatile pVtbl;~Base_141074A00(){pVtbl=g_000000014167F0C8;}};
struct Unknown_141074A00{void*p;~Unknown_141074A00(){sub_0000000140A02FE0(this);}};
struct Outer_141074A00:Base_141074A00{Unknown_141074A00 unknown;char pad10[16];~Outer_141074A00(){pVtbl=g_00000001416DE3E8;}};
struct Nested_141074A00:Base_141074A00{Unknown_141074A00 unknown;char pad10[8];Owned_141074A00*owned;~Nested_141074A00(){if(static_cast<const void*>(this)!=static_cast<const void*>(UnblockPlayerRequest_default_instance_)){pVtbl=g_00000001416F4A18;if(owned)owned->Destroy(1);}else pVtbl=g_00000001416F4A18;}};
struct Callback_141074A00{Tagged14005F1C0 tag;~Callback_141074A00(){auto p=tag.bHeap?reinterpret_cast<sub_0000000140064930_Object*>(tag.nValue&~1ull):reinterpret_cast<sub_0000000140064930_Object*>(&tag);if(p){p->Destroy(0);sub_000000014005EF70(&tag);}}};
struct Root_141074A00:Outer_141074A00{Nested_141074A00 nested;Callback_141074A00 callback;~Root_141074A00();};
// 0x0000000141074A00
Root_141074A00::~Root_141074A00(){}
