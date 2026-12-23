struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Object_0000000141147130;
void sub_0000000141147130(Object_0000000141147130* pThis);   // 0x0000000141147130
struct Element{char bytes[0x50];};struct Deque{Element** map;unsigned long long mapSize,offset,size;void Clear();};
// Inferred engine8-element block deque teardown; not MSVC stddeque whose blockcount differs for80B elements.
inline void Deque::Clear(){auto self=this;auto index=self->offset;auto end=index+self->size;for(;index!=end;++index){auto element=self->map[(index>>3)&(self->mapSize-1)]+(index&7);sub_0000000141147130((Object_0000000141147130*)element);}for(unsigned long long i=0;i<self->mapSize;++i){auto data=self->map[i];sub_0000000140BB4BD0()->Free(data);}auto map=self->map;sub_0000000140BB4BD0()->Free(map);}


// 0x0000000141147CA0
void sub_0000000141147CA0(Deque* self){self->Clear();}


