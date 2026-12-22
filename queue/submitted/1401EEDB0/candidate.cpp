struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct sub_00000001401EED50_Obj;
void sub_00000001401EED50(sub_00000001401EED50_Obj*); // 0x00000001401EED50
struct Element{char bytes[0x138];};struct Deque{Element** map;unsigned long long mapSize,offset,size;void Clear();};
// Inferred engine8-element block deque teardown; not MSVC stddeque whose blockcount differs for312B elements.
inline void Deque::Clear(){auto self=this;auto index=self->offset;auto end=index+self->size;for(;index!=end;++index){auto element=self->map[(index>>3)&(self->mapSize-1)]+(index&7);sub_00000001401EED50(reinterpret_cast<sub_00000001401EED50_Obj*>(element));}for(unsigned long long i=0;i<self->mapSize;++i){auto data=self->map[i];sub_0000000140BB4BD0()->Free(data);}auto map=self->map;sub_0000000140BB4BD0()->Free(map);}


// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_1401EEDB0 { Deque* value; };
// 0x00000001401EEDB0
void sub_00000001401EEDB0(Param0_1401EEDB0 self_p){ Deque* self = self_p.value;self->Clear();}
