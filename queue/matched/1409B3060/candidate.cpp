struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct SmallArray_140839220{void** data;long long size,capacity;};
void sub_000000014057EA60(SmallArray_140839220*,const SmallArray_140839220*); // 0x000000014057EA60
void sub_000000014098D5A0(void*); // 0x000000014098D5A0
struct Object_1409B3060{int kind;SmallArray_140839220 array;};
// Inferred copy assignment: leading kind and managed pointer array.
// 0x00000001409B3060
Object_1409B3060* sub_00000001409B3060(Object_1409B3060* self,const Object_1409B3060* source){self->kind=source->kind;auto from=&source->array;auto dest=&self->array;if(dest!=from){auto p=dest->data;auto end=p+dest->size;for(;p!=end;++p)if(*p)sub_000000014098D5A0(*p);if(dest->capacity>=0){auto memory=dest->data;sub_0000000140BB4BD0()->Free(memory);dest->data=nullptr;}sub_000000014057EA60(dest,from);}return self;}
