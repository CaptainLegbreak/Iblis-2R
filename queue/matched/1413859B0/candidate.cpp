struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
inline IAllocator* Allocator_14147D0(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=(IAllocator*)&g_DefaultAllocator;}return g_pAllocator;}
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30; // 0x0000000141CFBD30
struct Deletable_00000001413838D0;
extern Deletable_00000001413838D0* UDPPacket_default_instance_; // 0x0000000141D21790
extern void* g_000000014171F768[]; // 0x000000014171F768
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
// Non-original observed string, embedded virtual object and message prefix views.
struct String_14147D0{void* data;unsigned long long size;long long capacity;};
struct Child_14147D0{virtual void Destroy(int);};
struct Owner_14147D0{const void* table;String_14147D0 text;char pad20[0x18];ProtoString_14132B2C0* otherText;char pad40[0x20];Child_14147D0* child;};
// Destroys owned message fields while preserving shared defaults.
// 0x00000001413859B0
void sub_00000001413859B0(Owner_14147D0* p){auto canonical=p->otherText;if(canonical!=g_0000000141CFBD30){p->table=g_000000014171F768;if(canonical){auto text=(String_14147D0*)canonical;if(text->capacity>=0){void* data=text->data;sub_0000000140B3AC60()->Free(data);}Allocator_14147D0()->Free(canonical);}}else p->table=g_000000014171F768;if((void*)p!=(void*)UDPPacket_default_instance_&&p->child)p->child->Destroy(1);if(p->text.capacity>=0){void* data=p->text.data;sub_0000000140B3AC60()->Free(data);}p->table=g_000000014167F0C8;}



