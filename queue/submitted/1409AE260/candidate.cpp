extern void** g_0000000141D0CEA0; // 0x0000000141D0CEA0
using Allocate=void*(*)(void*,unsigned long long,unsigned long long);
struct Element_1409AE310{long long a,b;};
struct Array_1409AE310{Element_1409AE310* pData;long long nCount;unsigned long long nCapacity:63;unsigned long long notOwned:1;};
void sub_00000001409AE310(Array_1409AE310*,Element_1409AE310*); // 0x00000001409AE310
// iblis: differs capacity is canonically a signed tagged word; bitfield view preserves its high ownership bit during capacity update.
// Inferred16B array reserve:1.5x growth, ownership retention before move then owning new storage.
// 0x00000001409AE260
void sub_00000001409AE260(Array_1409AE310* self,unsigned long long requested){if(requested>self->nCapacity){auto capacity=self->nCapacity+self->nCapacity/2;if(capacity<requested)capacity=requested;self->nCapacity=capacity;unsigned long long bytes=capacity*16;Element_1409AE310* data;if(!bytes)data=nullptr;else data=static_cast<Element_1409AE310*>(((Allocate)g_0000000141D0CEA0[1])(&g_0000000141D0CEA0,bytes,8));sub_00000001409AE310(self,data);self->notOwned=0;self->pData=data;}}
