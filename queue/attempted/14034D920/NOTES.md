
## 2r-lanes0709-esk (esk), 2026-12-16 21:20:29

178raw171normalized vs182. Linked owned-object cleanup; candidate merges identical initializer/free sites from head/nonhead arms, original retainsboth. Canonical39E300 firstformal void* pUnused is genuinelyunused; passing nullptr emitsXORECX not inretail (LTCG dropped), notedseparateowner IPRA gap. Do not omit firstformal/fakeABI. Prior nullinitialization scopedafteremptylistcheck, earlycontinue, swappedhead/nonhead sourcebranches inert. Actual callbackandarray destruction reside in verified39E300, not guessedinline.

```cpp
#include "D2Assert.h"
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted initializer returns its static object, resultunused.
struct Object_140352DE0 {char pad[8];int type;int id;char pad10[0x188];Object_140352DE0* next;};
void sub_0000000140352DE0(void*,Object_140352DE0*); // 0x0000000140352DE0
struct Unit {int type;int field4;int id;char padc[0xfc];Object_140352DE0* first;};
// 0x000000014034D920
void sub_000000014034D920(void* unused,Unit* unit) {
 D2_ASSERT(unit);
 if(!unit->first)return;
 Object_140352DE0* previous=nullptr;
 for(auto object=unit->first;object;) {
  auto next=object->next;
  if(object->type==unit->type && object->id==unit->id) {
   if(previous){previous->next=next;sub_000000014075F1C0();sub_0000000140352DE0(nullptr,object);object=next;continue;}
   unit->first=next;sub_000000014075F1C0();sub_0000000140352DE0(nullptr,object);
  } else previous=object;
  object=next;
 }
}

```
