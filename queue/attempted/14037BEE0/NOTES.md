
## 2r-lanes0709-esk (esk), 2026-12-16 22:14:37

296Boriginal versus276/280B reconstructedbucket-record erase. OwningRecord destructor matches allchild/blob/record cleanup instructionsequence andmidfunctionRSI restoration. Mainlookup compilerhoistsrecord-next beforeIDcompare anddelays/widenskeyintowrongvolatile roles; native loadsnextseparately onnot-found andfound arms, withentryR10key/R8previous. Break-search+widenedkey280B; meaningful current/predecessorCursor Find model280B same, no referencealiases. Originalheapinitialization ordering beforeblob-dataguard retained (sideeffectsreal), actualFree slot20. No code/libraryidentityproven beyondengine hierarchical owned record cleanup. 3 groundedprobes.

```cpp
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs actual submitted initializer returns its static object, resultunusedhere.
struct Heap;struct HeapVtbl {void* slots[4];void (*Free)(Heap*,void*);};struct Heap {HeapVtbl* pVtbl;};
extern Heap g_0000000141D0B100; // 0x0000000141D0B100
// iblis: differs typed view of existing global heap and provenFree slot20.
struct Child {char pad[8];Child* next;};
struct Blob {char pad[8];void* data;};
struct Record {char pad0[8];unsigned id;char padc[0x14];Child* children;Blob* blob;char pad30[0x80];Record* next;
 __forceinline ~Record(){
  {auto child=children;while(child){auto next=child->next;sub_00000001407D0100();g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100,child);child=next;}}
  auto b=blob;if(b){sub_00000001407D0100();if(b->data)g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100,b->data);sub_00000001407D0100();g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100,b);}
 }
};
struct Bucket {char pad0[0x10];Record* first;char pad18[8];Bucket* next;};
// non-original: reconstructed singly-linked-list cursor retains the predecessor needed to unlink a match.
struct Cursor {Record* current;Record* previous;};
inline Cursor Find(Bucket* bucket,unsigned key){Record* previous=nullptr;for(auto record=bucket->first;record;record=record->next){if(record->id==key)return {record,previous};previous=record;}return {nullptr,previous};}
struct Owner {char pad[0x1b0];Bucket** buckets;};
// 0x000000014037BEE0
void sub_000000014037BEE0(Owner* self,void* unused,unsigned short id,unsigned char index) {
 const unsigned key=id;
 for(auto bucket=self->buckets[index];bucket;bucket=bucket->next) {
  auto cursor=Find(bucket,key);auto record=cursor.current;
  if(record){auto next=record->next;if(record==bucket->first)bucket->first=next;else cursor.previous->next=next;record->~Record();sub_00000001407D0100();g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100,record);return;}
 }
}

```

## 2r-l36k (claude), 2026-12-24 08:11:37Z

# 0x14037BEE0 notes (2r-l36k)

Removes a sleeping monster by id from act nAct's inactive lists (pGame+0x1B0): monster nodes at list+0x10, id at
node+8 (16-bit key), next at +0xB0; unlinks it (head or previous), frees its minion list and the node through the
inlines of the matched SUNITINACTIVE_FreeInactiveUnitLists (0x14037BA80). candidate.cpp builds on that file.

Left (same plateau as esk's try): the original aligns both loop heads (`nop word ptr [rax+rax]` before the outer
loop, `nop dword ptr [rax]` before the inner compare: the 16 missing bytes) and keeps the previous node in r8, the
next pointer in rdx; ours has no alignment and the two the other way. Tried: while loops, a next local, an Unlink
helper, a Find helper with out-params, an int/void* second parameter, an empty loop, walk.py 200 s (no gain). The
alignment may come from the profile (hot loops); worth a look by someone who knows match.py's PGO handling.
