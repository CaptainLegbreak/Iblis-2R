
## 2r-lanes0709-esk (esk), 2026-12-16 21:20:29

178raw171normalized vs182. Linked owned-object cleanup; candidate merges identical initializer/free sites from head/nonhead arms, original retainsboth. Canonical39E300 firstformal void* pUnused is genuinelyunused; passing nullptr emitsXORECX not inretail (LTCG dropped), notedseparateowner IPRA gap. Do not omit firstformal/fakeABI. Prior nullinitialization scopedafteremptylistcheck, earlycontinue, swappedhead/nonhead sourcebranches inert. Actual callbackandarray destruction reside in verified39E300, not guessedinline.

```cpp
#include "D2Assert.h"
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted initializer returns its static object, resultunused.
struct Object_14039E300 {char pad[8];int type;int id;char pad10[0x188];Object_14039E300* next;};
void sub_000000014039E300(void*,Object_14039E300*); // 0x000000014039E300
struct Unit {int type;int field4;int id;char padc[0xfc];Object_14039E300* first;};
// 0x0000000140398E40
void sub_0000000140398E40(void* unused,Unit* unit) {
 D2_ASSERT(unit);
 if(!unit->first)return;
 Object_14039E300* previous=nullptr;
 for(auto object=unit->first;object;) {
  auto next=object->next;
  if(object->type==unit->type && object->id==unit->id) {
   if(previous){previous->next=next;sub_00000001407D0100();sub_000000014039E300(nullptr,object);object=next;continue;}
   unit->first=next;sub_00000001407D0100();sub_000000014039E300(nullptr,object);
  } else previous=object;
  object=next;
 }
}

```
