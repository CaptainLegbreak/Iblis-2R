struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
Allocator* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// iblis: differs typed allocator vtable view.
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs verified initializer return is unused.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct D2UnitStrc{char pad[0x124];unsigned flags,flags2;};
void sub_00000001402625E0(D2UnitStrc*); // 0x00000001402625E0
struct Owner_1401F7A30;
void sub_00000001401F7A30(Owner_1401F7A30*); // 0x00000001401F7A30
struct Room{void*allocation;char pad8[0x30];void*buffer;char pad40[0x28];void*array;unsigned long long count;long long tag;char pad80[0x28];D2UnitStrc*first;};
// 0x00000001401F7DE0
void sub_00000001401F7DE0(Room*room){while(auto unit=room->first){auto flags=unit->flags;if(!(flags&0x400000))unit->flags2|=0x20;unit->flags=flags|0x800000;sub_00000001402625E0(unit);}if(room->buffer){auto buffer=room->buffer;sub_000000014075F1C0();reinterpret_cast<Allocator*>((char*)&allocator)->Free(buffer);room->buffer=nullptr;}sub_00000001401F7A30(reinterpret_cast<Owner_1401F7A30*>(room));sub_000000014075F1C0();if(room->allocation)reinterpret_cast<Allocator*>((char*)&allocator)->Free(room->allocation);sub_000000014075F1C0();if(room->tag>=0){auto array=room->array;sub_0000000140B3AC60()->Free(array);room->array=nullptr;}reinterpret_cast<Allocator*>((char*)&allocator)->Free(room);}
