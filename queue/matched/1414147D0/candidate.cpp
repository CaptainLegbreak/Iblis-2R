struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* Allocator_14147D0(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=(IAllocator*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
struct Deletable_00000001414126F0;
extern Deletable_00000001414126F0* g_0000000141E10968; // 0x0000000141E10968
extern void* g_000000014180C748[]; // 0x000000014180C748
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
// Non-original observed string, embedded virtual object and message prefix views.
struct String_14147D0{void* data;unsigned long long size;long long capacity;};
struct Child_14147D0{virtual void Destroy(int);};
struct Owner_14147D0{const void* table;String_14147D0 text;char pad20[0x18];ProtoString_1413B9650* otherText;char pad40[0x20];Child_14147D0* child;};
// Destroys owned message fields while preserving shared defaults.
// 0x00000001414147D0
void sub_00000001414147D0(Owner_14147D0* p){auto canonical=p->otherText;if(canonical!=g_0000000141DEAF58){p->table=g_000000014180C748;if(canonical){auto text=(String_14147D0*)canonical;if(text->capacity>=0){void* data=text->data;sub_0000000140BB4BD0()->Free(data);}Allocator_14147D0()->Free(canonical);}}else p->table=g_000000014180C748;if((void*)p!=(void*)g_0000000141E10968&&p->child)p->child->Destroy(1);if(p->text.capacity>=0){void* data=p->text.data;sub_0000000140BB4BD0()->Free(data);}p->table=g_000000014176C5F0;}



