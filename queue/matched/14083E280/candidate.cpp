extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Element_14083E280 { char _unk0x00[0x10]; };
struct Vector_14083E280 { Element_14083E280* pBegin; Element_14083E280* pEnd; Element_14083E280* pCapacity; };
struct Context_14083E280 { char unk0[0x20]; char first[0x18]; Vector_14083E280 entries; };
struct Pool_140511B90;
struct Registry_140511B90
{
    Pool_140511B90& Assure();   // 0x0000000140511B90
};
void sub_0000000140534580(void*,int); // 0x0000000140534580
// iblis: differs this unit declares it on its own view of the same types
struct Registry_14066C7B0 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

void sub_00000001407C7F50(void*,Element_14083E280*,Element_14083E280*,Element_14083E280*); // 0x00000001407C7F50
void sub_00000001407C7EC0(Vector_14083E280*,Element_14083E280*,unsigned long long,unsigned long long); // 0x00000001407C7EC0
// iblis: differs this unit declares it on its own view of the same types
// 0x000000014083E280
void sub_000000014083E280(void* pContext)
{
 Context_14083E280* p=(Context_14083E280*)&((Registry_140511B90*)pContext)->Assure();
 sub_0000000140534580(p->first,1024);
 Vector_14083E280* pEntries=&p->entries;
 if((unsigned long long)(pEntries->pCapacity-pEntries->pBegin)<1024) {
  unsigned long long nSize=pEntries->pEnd-pEntries->pBegin;
  struct Allocator { struct VTable { void* slot0; void* (*Alloc)(Allocator*,unsigned long long,unsigned long long); }* pVTable; };
  Allocator* pAllocator=(Allocator*)sub_000000014066C7B0();
  auto pfn=pAllocator->pVTable->Alloc;
  Element_14083E280* pNew=(Element_14083E280*)pfn(pAllocator,16384,8);
  sub_00000001407C7F50(nullptr,pEntries->pBegin,pEntries->pEnd,pNew);
  // non-original: compiler barrier, keeps the original order of the statements around it
  _ReadWriteBarrier();
  sub_00000001407C7EC0(pEntries,pNew,nSize,1024);
 }
}


