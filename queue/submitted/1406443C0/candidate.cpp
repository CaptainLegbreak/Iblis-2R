struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
typedef void(*FreeHook_14076D540)(void*);
extern FreeHook_14076D540 g_0000000141EF86A0; // 0x0000000141EF86A0
void sub_00000001406435A0(void*); // 0x00000001406435A0
// iblis: differs Native call passes the owned object pointer in RCX; existing void() declarations omit the observed parameter.
inline void FreeMemory_1406443C0(void* memory){auto release=g_0000000141EF86A0;if(release)release(memory);else sub_0000000140BB4BD0()->Free(memory);}
struct Block_1406443C0{char unknown[0x100];void* data;};
struct Object_1406443C0{Block_1406443C0* block;char unknown[0x2A0-8];void* first;void* second;};
// Inferred owned block/data cleanup and two trailing resource slots; canonical observed one-argument free hook.
// 0x00000001406443C0
void sub_00000001406443C0(Object_1406443C0* self){if(self->block){FreeMemory_1406443C0(self->block->data);FreeMemory_1406443C0(self->block);self->block=nullptr;}if(self->first)sub_00000001406435A0(self->first);self->second=nullptr;self->first=nullptr;}


