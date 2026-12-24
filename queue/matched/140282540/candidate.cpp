// iblis: std:c++17
struct IAllocator_415AEB00;struct AllocatorVtbl{void*slot0;void*(*Alloc)(IAllocator_415AEB00*,unsigned long long,unsigned long long);void*slots[2];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVtbl*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141C1BEE0; // 0x0000000141C1BEE0
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140063F50{unsigned long long nBuckets;void*ppBuckets;};
void sub_0000000140063F50(Map_140063F50*); // 0x0000000140063F50
struct Header{void*data;unsigned long long count;long long capacity;Map_140063F50 map;};
struct Element_140220A40{unsigned char bytes[192];};
struct Array_140220A40{Element_140220A40*pData;long long nSize;
// non-original: explicit shared-word ownership/capacity view models the observed low63-bit clear.
union{long long nCapacity;struct{unsigned long long capacity:63;unsigned long long notOwned:1;};};};
void sub_0000000140220A40(Array_140220A40*,Element_140220A40*); // 0x0000000140220A40
struct Object{char pad[0x500];Array_140220A40 array;Header*header;};
__forceinline void Shrink(Array_140220A40*array){auto cap=static_cast<unsigned long long>(array->nCapacity)&0x7fffffffffffffffull;auto count=static_cast<unsigned long long>(array->nSize);if(count<cap&&array->nCapacity>=0){if(count){auto alloc=sub_0000000140B3AC60();auto memory=static_cast<Element_140220A40*>(alloc->pVtbl->Alloc(alloc,count*sizeof(Element_140220A40),16));sub_0000000140220A40(array,memory);array->pData=memory;array->nCapacity=static_cast<unsigned long long>(array->nSize)&0x7fffffffffffffffull;}else{if (count<cap&&array->nCapacity>=0)
{
auto data=array->pData;auto alloc=sub_0000000140B3AC60();alloc->pVtbl->Free(alloc,data);
}array->pData=nullptr;array->capacity=0;}}}
// 0x0000000140282540
void sub_0000000140282540(Object*object){auto header=object->header;if(header){sub_000000014075F1C0();sub_0000000140063F50(&header->map);if(header->capacity>=0){auto data=header->data;auto alloc=sub_0000000140B3AC60();alloc->pVtbl->Free(alloc,data);header->data=nullptr;}g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0,header);}object->header=nullptr;object->array.nSize=0;Shrink(&object->array);}
