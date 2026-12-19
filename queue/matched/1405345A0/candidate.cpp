
#include <new>
#include <utility>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Non-original inferred nested two-word shared ownership member; move preserves both source nulls.
struct Shared_5345A0{void*object,*rep;Shared_5345A0(Shared_5345A0&&other):object(other.object),rep(other.rep){other.object=nullptr;other.rep=nullptr;}};
struct Element_140535020{void*p00;Shared_5345A0 shared;Element_140535020(Element_140535020&&other):p00(other.p00),shared(std::move(other.shared)){}};
struct Array_140535020{Element_140535020*pData;unsigned long long nSize,nCapacity:63,bFlag:1;};
void* sub_0000000140535020(Array_140535020*,unsigned long long); // 0x0000000140535020
struct Element_1405381C0;
void sub_00000001405381C0(Element_1405381C0*,Element_1405381C0*); // 0x00000001405381C0
// Non-original inferred three-word shared-reference element move model, canonical destroy-range remains opaque.
// 0x00000001405345A0
void sub_00000001405345A0(Array_140535020*p,unsigned long long required){if(required>p->nCapacity){auto data=(Element_140535020*)sub_0000000140535020(p,required);auto out=data;for(auto it=p->pData,end=it+p->nSize;it!=end;++it,++out)new(out)Element_140535020(std::move(*it));sub_00000001405381C0((Element_1405381C0*)p->pData,(Element_1405381C0*)(p->pData+p->nSize));if(!p->bFlag){auto old=p->pData;sub_0000000140BB4BD0()->Free(old);}p->pData=data;p->bFlag=0;}}
