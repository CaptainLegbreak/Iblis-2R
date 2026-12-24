
#include <xmmintrin.h>
struct Block_1409169A0{void* pHandle;void* pMemory;unsigned long long nRange;};
struct Allocator_1409169A0{Block_1409169A0 Allocate(unsigned long long,unsigned int); // 0x0000000140890160
};
struct Data_1409169A0{__m128 first,second,third,fourth,fifth;};
struct Context_1409169A0;
struct VTable_1409169A0{void* slots[0x248/8];void(*Upload)(Context_1409169A0*,unsigned int,void*,unsigned int,unsigned int);};
struct Context_1409169A0{VTable_1409169A0* pVtbl;};
struct Device_1409169A0{char unknown0[0x20];Context_1409169A0 context;};
struct Owner_1409169A0{void* p0;Device_1409169A0* pDevice;};
// 0x00000001409169A0
void sub_00000001409169A0(Allocator_1409169A0* pAllocator,Owner_1409169A0* pOwner,unsigned int nSlot,const Data_1409169A0* pData){Block_1409169A0 block=pAllocator->Allocate(80,256);__m128 first=pData->first;const auto range=block.nRange;auto handle=block.pHandle;const unsigned long long offset=static_cast<unsigned int>(range);auto address=(reinterpret_cast<unsigned long long>(block.pMemory)+15)&~15ULL;auto dest=reinterpret_cast<Data_1409169A0*>(address);dest->first=first;dest->second=pData->second;dest->third=pData->third;dest->fourth=pData->fourth;dest->fifth=pData->fifth;auto context=&pOwner->pDevice->context;context->pVtbl->Upload(context,nSlot,handle,offset,static_cast<unsigned int>(range>>32));}
