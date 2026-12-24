// iblis: std:c++17
// Standard header-light placement new; stock headers currently lack crtdbg.h. No compiler/settings changes.
inline void*operator new(unsigned long long,void*p)noexcept{return p;}
using Size=unsigned long long;
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Alloc(Size,unsigned);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Actual current Items448 record extent, all source fields are trivial scalar/array data.
struct ItemRow{unsigned char fields[448];};
struct ItemRows{ItemRow*data;Size size,capacity;ItemRows(ItemRows&&);};
inline void*AllocateItems(Size bytes){auto allocator=sub_0000000140B3AC60();return allocator->Alloc(bytes,16);}
// Source-known generic nontrivial row-vector move constructor from supported LoadCodeTxt template;
// current Items loader268150 independently matches with this actual448-byte specialization as its opaque move.
// Actual supported constructor calls the ordinary MoveFrom range implementation after scalar zero initialization.
__forceinline void MoveFrom(ItemRows*self,ItemRows&source){
 const Size mask=0x7fffffffffffffffull;
 if((long long)source.capacity>=0){self->data=source.data;self->size=source.size;self->capacity=source.capacity&mask;source.capacity&=~mask;source.data=nullptr;source.size=0;}
 else{auto first=source.data;auto last=first+source.size;Size count=last-first;self->data=static_cast<ItemRow*>(AllocateItems(count*sizeof(ItemRow)));self->capacity=count&mask;auto out=self->data;while(first!=last){new(out) ItemRow;*out=*first;++out;++first;}self->size=count;}
}
// 0x0000000140222130
ItemRows::ItemRows(ItemRows&&source):data(nullptr),size(0),capacity(0){MoveFrom(this,source);}
