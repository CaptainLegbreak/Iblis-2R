struct Unit;
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x14075F1C0
// iblis: differs The actual independently submitted initializer returns its static object; old callers declared void, and the return is unused here.
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x140B3AC60
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
void sub_000000014023DD50(Unit*); // 0x14023DD50
struct Entry{char pad[24];void* payload;};struct Node{char pad[16];Node* next;};
struct Inventory{unsigned signature;char pad[12];Unit* first;char pad2[8];Entry* entries;unsigned long long count;long long capacity;char pad3[8];Unit* cursor;char pad4[8];Node* nodes;};
// 0x14023DFE0
void sub_000000014023DFE0(Inventory* self){if(!self||self->signature!=0x1020304)return;if(self->cursor)sub_000000014023DD50(self->cursor);while(self->first)sub_000000014023DD50(self->first);for(unsigned long long i=0;i<self->count;++i){auto& entry=self->entries[i];if(entry.payload){sub_000000014075F1C0();auto p=entry.payload;if(p)reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(p);}}self->count=0;auto node=self->nodes;while(node){auto next=node->next;sub_000000014075F1C0();reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(node);node=next;}sub_000000014075F1C0();if(self->capacity>=0){auto entries=self->entries;sub_0000000140B3AC60()->Free(entries);self->entries=nullptr;}reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(self);}
