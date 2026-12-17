#include <new>
struct IAllocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
extern const char g_0000000141755610[]; // 0x0000000141755610
void sub_00000001413416E0(void*); // 0x00000001413416E0
void sub_0000000141340650(void*); // 0x0000000141340650
struct Ref{virtual void Destroy(unsigned);char gap8[0x10];int count;};
struct Owner{void* first;const void* vptr;char prefix[0xC0];Ref* ref;};
// 0x0000000141340B00
Owner* sub_0000000141340B00(Owner* self,unsigned flags){if(self->ref){if(--self->ref->count<=0)self->ref->Destroy(1);}self->ref=nullptr;sub_00000001413416E0(reinterpret_cast<char*>(self)+0x30);self->vptr=g_0000000141755610;sub_0000000141340650(reinterpret_cast<char*>(self)+0x10);if(flags&1)GetAllocator()->Free(self);return self;}
