struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Object_00000001410C2AF0;
void sub_00000001410C2AF0(Object_00000001410C2AF0* pThis);   // 0x00000001410C2AF0
struct Element{char bytes[0x50];};struct Deque{Element** map;unsigned long long mapSize,offset,size;void Clear();};
// Inferred engine8-element block deque teardown; not MSVC stddeque whose blockcount differs for80B elements.
inline void Deque::Clear(){auto self=this;auto index=self->offset;auto end=index+self->size;for(;index!=end;++index){auto element=self->map[(index>>3)&(self->mapSize-1)]+(index&7);sub_00000001410C2AF0((Object_00000001410C2AF0*)element);}for(unsigned long long i=0;i<self->mapSize;++i){auto data=self->map[i];sub_0000000140B3AC60()->Free(data);}auto map=self->map;sub_0000000140B3AC60()->Free(map);}


// 0x00000001410C3660
void sub_00000001410C3660(Deque* self){self->Clear();}


