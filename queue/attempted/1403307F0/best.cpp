struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual submitted initializer returns its static object, resultunusedhere.
struct Heap;struct HeapVtbl {void* slots[4];void (*Free)(Heap*,void*);};struct Heap {HeapVtbl* pVtbl;};
extern Heap g_0000000141C1BEE0; // 0x0000000141C1BEE0
// iblis: differs typed view of existing global heap and provenFree slot20.
struct Child {char pad[8];Child* next;};
struct Blob {char pad[8];void* data;};
struct Record {char pad0[8];unsigned id;char padc[0x14];Child* children;Blob* blob;char pad30[0x80];Record* next;
 __forceinline ~Record(){
  {auto child=children;while(child){auto next=child->next;sub_000000014075F1C0();g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0,child);child=next;}}
  auto b=blob;if(b){sub_000000014075F1C0();if(b->data)g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0,b->data);sub_000000014075F1C0();g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0,b);}
 }
};
struct Bucket {char pad0[0x10];Record* first;char pad18[8];Bucket* next;};
// Reconstructed singly-linked-list cursor retains the predecessor needed to unlink a match.
struct Cursor {Record* current;Record* previous;};
inline Cursor Find(Bucket* bucket,unsigned key){Record* previous=nullptr;for(auto record=bucket->first;record;record=record->next){if(record->id==key)return {record,previous};previous=record;}return {nullptr,previous};}
struct Owner {char pad[0x1b0];Bucket** buckets;};
// 0x00000001403307F0
void sub_00000001403307F0(Owner* self,void* unused,unsigned short id,unsigned char index) {
 const unsigned key=id;
 for(auto bucket=self->buckets[index];bucket;bucket=bucket->next) {
  auto cursor=Find(bucket,key);auto record=cursor.current;
  if(record){auto next=record->next;if(record==bucket->first)bucket->first=next;else cursor.previous->next=next;record->~Record();sub_000000014075F1C0();g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0,record);return;}
 }
}
