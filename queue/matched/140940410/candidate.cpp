struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Array_140510050{void** data;long long size,capacity;};
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050
struct Owner_98D5A0;
void sub_000000014091A9E0(Owner_98D5A0*owner);   // 0x000000014091A9E0
struct Object_140940410{int kind;Array_140510050 array;};
// Inferred copy assignment: leading kind and managed pointer array.
// 0x0000000140940410
Object_140940410* sub_0000000140940410(Object_140940410* self,const Object_140940410* source){self->kind=source->kind;auto from=&source->array;auto dest=&self->array;if(dest!=from){auto p=dest->data;auto end=p+dest->size;for(;p!=end;++p)if(*p)sub_000000014091A9E0((Owner_98D5A0*)(*p));if(dest->capacity>=0){auto memory=dest->data;sub_0000000140B3AC60()->Free(memory);dest->data=nullptr;}sub_0000000140510050(dest, (Array_140510050*)from);}return self;}
