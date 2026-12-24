
#include <new>
#include <utility>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Non-original inferred nested two-word shared ownership member; move preserves both source nulls.
struct Shared_5345A0{void*object,*rep;Shared_5345A0(Shared_5345A0&&other):object(other.object),rep(other.rep){other.object=nullptr;other.rep=nullptr;}};
struct Element_1404C6780{void*p00;Shared_5345A0 shared;Element_1404C6780(Element_1404C6780&&other):p00(other.p00),shared(std::move(other.shared)){}};
struct Array_1404C6780{Element_1404C6780*pData;unsigned long long nSize,nCapacity:63,bFlag:1;};
void* sub_00000001404C6780(Array_1404C6780*,unsigned long long); // 0x00000001404C6780
struct Element_1404C9920;
void sub_00000001404C9920(Element_1404C9920*,Element_1404C9920*); // 0x00000001404C9920
// Non-original inferred three-word shared-reference element move model, canonical destroy-range remains opaque.
// 0x00000001404C5D00
void sub_00000001404C5D00(Array_1404C6780*p,unsigned long long required){if(required>p->nCapacity){auto data=(Element_1404C6780*)sub_00000001404C6780(p,required);auto out=data;for(auto it=p->pData,end=it+p->nSize;it!=end;++it,++out)new(out)Element_1404C6780(std::move(*it));sub_00000001404C9920((Element_1404C9920*)p->pData,(Element_1404C9920*)(p->pData+p->nSize));if(!p->bFlag){auto old=p->pData;sub_0000000140B3AC60()->Free(old);}p->pData=data;p->bFlag=0;}}
