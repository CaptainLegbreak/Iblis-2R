extern char g_0000000141C1BEE0[];   // 0x0000000141C1BEE0
#include "D2Assert.h"
// Actual verified destructor body, internal noinline linkage exposes its true unused-argument contract.
namespace {
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs initializer result is unused.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


struct Object_140352DE0
{
    char pad0[8];int type,id,otherType,otherId;char pad18[0x40];
    void* pData;                                // 0x58
    unsigned long long nSize;                   // 0x60
    long long nCapacity;                        // 0x68
    char aUnknown70[0x170 - 0x70];
    Tagged14005F1C0 tCallback;        // 0x170
 char pad178[0x20];Object_140352DE0* next;
};

// Destroys the object's callback and array storage, then returns the object to the pool allocator.
__declspec(noinline)
// 0x0000000140352DE0
static void sub_0000000140352DE0(void* pUnused, Object_140352DE0* pObject)
{
    if (!pObject)
        return;
    sub_0000000140064930_Object* pCallback;
    if (pObject->tCallback.bHeap)
        pCallback = (sub_0000000140064930_Object*)(pObject->tCallback.nValue & ~1ull);
    else
        pCallback = (sub_0000000140064930_Object*)&pObject->tCallback;
    if (pCallback)
    {
        pCallback->Destroy(0);
        sub_000000014005EF70(&pObject->tCallback);
    }
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->pData = 0;
    }
    reinterpret_cast<IAllocator_415AEB00*>(g_0000000141C1BEE0)->Free(pObject);
}

struct Unit {int type;int field4;int id;char padc[0xfc];Object_140352DE0* first;};
// 0x000000014034D9E0
void sub_000000014034D9E0(void* unused,Unit* unit,Unit* other) {
 if(!unit||!other)return;
 if(!unit->first)return;
 Object_140352DE0* previous=nullptr;
 for(auto object=unit->first;object;) {
  auto next=object->next;
  if(object->type==unit->type && object->id==unit->id && object->otherType==other->type && object->otherId==other->id) {
   if(previous){previous->next=next;sub_000000014075F1C0();sub_0000000140352DE0(nullptr,object);object=next;continue;}
   unit->first=next;sub_000000014075F1C0();sub_0000000140352DE0(nullptr,object);
  } else previous=object;
  object=next;
 }
}

}
