
#include <xmmintrin.h>
struct Block_140989540{void* pHandle;void* pMemory;unsigned long long nRange;};
struct Allocator_140989540{Block_140989540 Allocate(unsigned long long,unsigned int); // 0x0000000140901700
};
struct Data_140989540{__m128 first,second,third,fourth,fifth;};
struct Context_140989540;
struct VTable_140989540{void* slots[0x248/8];void(*Upload)(Context_140989540*,unsigned int,void*,unsigned int,unsigned int);};
struct Context_140989540{VTable_140989540* pVtbl;};
struct Device_140989540{char unknown0[0x20];Context_140989540 context;};
struct Owner_140989540{void* p0;Device_140989540* pDevice;};
// 0x0000000140989540
void sub_0000000140989540(Allocator_140989540* pAllocator,Owner_140989540* pOwner,unsigned int nSlot,const Data_140989540* pData){Block_140989540 block=pAllocator->Allocate(80,256);__m128 first=pData->first;const auto range=block.nRange;auto handle=block.pHandle;const unsigned long long offset=static_cast<unsigned int>(range);auto address=(reinterpret_cast<unsigned long long>(block.pMemory)+15)&~15ULL;auto dest=reinterpret_cast<Data_140989540*>(address);dest->first=first;dest->second=pData->second;dest->third=pData->third;dest->fourth=pData->fourth;dest->fifth=pData->fifth;auto context=&pOwner->pDevice->context;context->pVtbl->Upload(context,nSlot,handle,offset,static_cast<unsigned int>(range>>32));}
