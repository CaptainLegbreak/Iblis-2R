struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
Allocator* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// iblis: differs typed allocator vtable view.
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
// iblis: differs verified initializer return is unused.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct D2UnitStrc{char pad[0x124];unsigned flags,flags2;};
void sub_00000001402AA350(D2UnitStrc*); // 0x00000001402AA350
struct Owner_14023CBA0;
void sub_000000014023CBA0(Owner_14023CBA0*); // 0x000000014023CBA0
struct Room{void*allocation;char pad8[0x30];void*buffer;char pad40[0x28];void*array;unsigned long long count;long long tag;char pad80[0x28];D2UnitStrc*first;};
// 0x000000014023CF50
void sub_000000014023CF50(Room*room){while(auto unit=room->first){auto flags=unit->flags;if(!(flags&0x400000))unit->flags2|=0x20;unit->flags=flags|0x800000;sub_00000001402AA350(unit);}if(room->buffer){auto buffer=room->buffer;sub_00000001407D0100();reinterpret_cast<Allocator*>((char*)&allocator)->Free(buffer);room->buffer=nullptr;}sub_000000014023CBA0(reinterpret_cast<Owner_14023CBA0*>(room));sub_00000001407D0100();if(room->allocation)reinterpret_cast<Allocator*>((char*)&allocator)->Free(room->allocation);sub_00000001407D0100();if(room->tag>=0){auto array=room->array;sub_0000000140BB4BD0()->Free(array);room->array=nullptr;}reinterpret_cast<Allocator*>((char*)&allocator)->Free(room);}
