// iblis: std:c++17
// Ordinary rare-affix row-vector move constructor, anchored by full ItemTbls848
// and the current72B rows/CompileTxt value-return path.
using Size=unsigned long long;
inline void*operator new(Size,void*p)noexcept{return p;}
struct IAllocator_415AEB00;
struct AllocatorVtbl {void*slot0;void*(*Alloc)(IAllocator_415AEB00*,Size,Size);void*slots[2];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVtbl*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Exact primary ItemTbls.cpp80 record declaration; no invented copy ctor.
struct D2RareAffixTxt {char unk0[12];unsigned short wStringId,wVersion,wIType[7],wEType[4];char szName[32];char unk46[2];};
static_assert(sizeof(D2RareAffixTxt)==72,"rare-affix row extent");
struct Array {D2RareAffixTxt*data;Size size;Size capacity:63;Size notOwned:1;Array(Array&&);};
// 0x0000000140268D70
Array::Array(Array&&other):data(nullptr),size(0),capacity(0),notOwned(0){
 auto self=this;auto source=&other;auto first=source->data;
 if(!source->notOwned){
  self->data=first;self->size=source->size;self->capacity=source->capacity;
  source->capacity=0;source->data=nullptr;source->size=0;
 }else{
  auto end=first+source->size;Size count=end-first;
  auto allocator=sub_0000000140BB4BD0();
  auto destination=static_cast<D2RareAffixTxt*>(allocator->pVtbl->Alloc(allocator,count*sizeof(D2RareAffixTxt),16));
  self->data=destination;self->capacity=count;self->notOwned=0;
  // Start trivial row lifetimes before assigning all metadata bytes.
  for(Size i=0;i<count;++i)new(destination+i)D2RareAffixTxt;
  while(first!=end){*destination=*first;++destination;++first;}
  self->size=count;
 }
}
