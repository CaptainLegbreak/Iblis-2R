extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Element_1408AF680 { char _unk0x00[0x10]; };
struct Vector_1408AF680 { Element_1408AF680* pBegin; Element_1408AF680* pEnd; Element_1408AF680* pCapacity; };
struct Context_1408AF680 { char unk0[0x20]; char first[0x18]; Vector_1408AF680 entries; };
struct Pool_1405805A0;
struct Registry_1405805A0
{
    Pool_1405805A0& Assure();   // 0x00000001405805A0
};
void sub_00000001405A2EB0(void*,int); // 0x00000001405A2EB0
// iblis: differs this unit declares it on its own view of the same types
struct IAllocator_14053D7B0 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_14053D7B0* sub_00000001406DC3E0(); // 0x00000001406DC3E0

void sub_0000000140839110(void*,Element_1408AF680*,Element_1408AF680*,Element_1408AF680*); // 0x0000000140839110
void sub_0000000140839080(Vector_1408AF680*,Element_1408AF680*,unsigned long long,unsigned long long); // 0x0000000140839080
// iblis: differs this unit declares it on its own view of the same types
// 0x00000001408AF680
void sub_00000001408AF680(void* pContext)
{
 Context_1408AF680* p=(Context_1408AF680*)&((Registry_1405805A0*)pContext)->Assure();
 sub_00000001405A2EB0(p->first,1024);
 Vector_1408AF680* pEntries=&p->entries;
 if((unsigned long long)(pEntries->pCapacity-pEntries->pBegin)<1024) {
  unsigned long long nSize=pEntries->pEnd-pEntries->pBegin;
  struct Allocator { struct VTable { void* slot0; void* (*Alloc)(Allocator*,unsigned long long,unsigned long long); }* pVTable; };
  Allocator* pAllocator=(Allocator*)sub_00000001406DC3E0();
  auto pfn=pAllocator->pVTable->Alloc;
  Element_1408AF680* pNew=(Element_1408AF680*)pfn(pAllocator,16384,8);
  sub_0000000140839110(nullptr,pEntries->pBegin,pEntries->pEnd,pNew);
  // non-original: compiler barrier, keeps the original order of the statements around it
  _ReadWriteBarrier();
  sub_0000000140839080(pEntries,pNew,nSize,1024);
 }
}


