struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
typedef void(*FreeHook_1406FD790)(void*);
extern FreeHook_1406FD790 g_0000000141E09438; // 0x0000000141E09438
void Release(void*); // 0x00000001405D3C30
// iblis: differs Native call passes the owned object pointer in RCX; existing void() declarations omit the observed parameter.
inline void FreeMemory_1405D4A50(void* memory){auto release=g_0000000141E09438;if(release)release(memory);else sub_0000000140B3AC60()->Free(memory);}
struct Block_1405D4A50{char unknown[0x100];void* data;};
struct Object_1405D4A50{Block_1405D4A50* block;char unknown[0x2A0-8];void* first;void* second;};
// Inferred owned block/data cleanup and two trailing resource slots; canonical observed one-argument free hook.
// 0x00000001405D4A50
void sub_00000001405D4A50(Object_1405D4A50* self){if(self->block){FreeMemory_1405D4A50(self->block->data);FreeMemory_1405D4A50(self->block);self->block=nullptr;}if(self->first)Release(self->first);self->second=nullptr;self->first=nullptr;}


