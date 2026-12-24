extern void** g_0000000141C1DCD0; // 0x0000000141C1DCD0
using Allocate=void*(*)(void*,unsigned long long,unsigned long long);
struct Element_14093B6C0{long long a,b;};
struct Array_14093B6C0{Element_14093B6C0* pData;long long nCount;unsigned long long nCapacity:63;unsigned long long notOwned:1;};
void sub_000000014093B6C0(Array_14093B6C0*,Element_14093B6C0*); // 0x000000014093B6C0
// iblis: differs capacity is canonically a signed tagged word; bitfield view preserves its high ownership bit during capacity update.
// Inferred16B array reserve:1.5x growth, ownership retention before move then owning new storage.
// 0x000000014093B610
void sub_000000014093B610(Array_14093B6C0* self,unsigned long long requested){if(requested>self->nCapacity){auto capacity=self->nCapacity+self->nCapacity/2;if(capacity<requested)capacity=requested;self->nCapacity=capacity;unsigned long long bytes=capacity*16;Element_14093B6C0* data;if(!bytes)data=nullptr;else data=static_cast<Element_14093B6C0*>(((Allocate)g_0000000141C1DCD0[1])(&g_0000000141C1DCD0,bytes,8));sub_000000014093B6C0(self,data);self->notOwned=0;self->pData=data;}}
