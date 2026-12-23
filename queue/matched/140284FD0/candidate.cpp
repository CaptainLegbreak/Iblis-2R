struct Unit;
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
// iblis: differs The actual independently submitted initializer returns its static object; old callers declared void, and the return is unused here.
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x140BB4BD0
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
void sub_0000000140284D40(Unit*); // 0x140284D40
struct Entry{char pad[24];void* payload;};struct Node{char pad[16];Node* next;};
struct Inventory{unsigned signature;char pad[12];Unit* first;char pad2[8];Entry* entries;unsigned long long count;long long capacity;char pad3[8];Unit* cursor;char pad4[8];Node* nodes;};
// 0x140284FD0
void sub_0000000140284FD0(Inventory* self){if(!self||self->signature!=0x1020304)return;if(self->cursor)sub_0000000140284D40(self->cursor);while(self->first)sub_0000000140284D40(self->first);for(unsigned long long i=0;i<self->count;++i){auto& entry=self->entries[i];if(entry.payload){sub_00000001407D0100();auto p=entry.payload;if(p)reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(p);}}self->count=0;auto node=self->nodes;while(node){auto next=node->next;sub_00000001407D0100();reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(node);node=next;}sub_00000001407D0100();if(self->capacity>=0){auto entries=self->entries;sub_0000000140BB4BD0()->Free(entries);self->entries=nullptr;}reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(self);}
