struct sub_0000000140069E80_Object{virtual void Destroy(int);};
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
void sub_0000000140A7CCF0(void*); // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
extern void* g_00000001417CBD98[]; // 0x00000001417CBD98
extern const char g_00000001417E23E8[]; // 0x00000001417E23E8
struct Nested_1410F8B00;
struct Deletable_000000014122BDE0;
extern Deletable_000000014122BDE0* BlockPlayerRequest_default_instance_; // 0x0000000141E10008
struct Owned_1410F8B00{virtual void Destroy(unsigned);};
// non-original: volatile vtable views and branch-local nested-vtable stores retain observed base destruction phases and comparison flags.
struct Base_1410F8B00{const void*volatile pVtbl;~Base_1410F8B00(){pVtbl=g_000000014176C5F0;}};
struct Unknown_1410F8B00{void*p;~Unknown_1410F8B00(){sub_0000000140A7CCF0(this);}};
struct Outer_1410F8B00:Base_1410F8B00{Unknown_1410F8B00 unknown;char pad10[16];~Outer_1410F8B00(){pVtbl=g_00000001417CBD98;}};
struct Nested_1410F8B00:Base_1410F8B00{Unknown_1410F8B00 unknown;char pad10[8];Owned_1410F8B00*owned;~Nested_1410F8B00(){if(static_cast<const void*>(this)!=static_cast<const void*>(BlockPlayerRequest_default_instance_)){pVtbl=g_00000001417E23E8;if(owned)owned->Destroy(1);}else pVtbl=g_00000001417E23E8;}};
struct Callback_1410F8B00{Tagged14005F1C0 tag;~Callback_1410F8B00(){auto p=tag.bHeap?reinterpret_cast<sub_0000000140069E80_Object*>(tag.nValue&~1ull):reinterpret_cast<sub_0000000140069E80_Object*>(&tag);if(p){p->Destroy(0);sub_000000014005F1C0(&tag);}}};
struct Root_1410F8B00:Outer_1410F8B00{Nested_1410F8B00 nested;Callback_1410F8B00 callback;~Root_1410F8B00();};
// 0x00000001410F8B00
Root_1410F8B00::~Root_1410F8B00(){}
