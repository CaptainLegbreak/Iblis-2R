// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* slot0;
    void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
    void* slots[2];
    void (*Free)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
// iblis: differs verified initializer result unused.
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs reviewed explicit allocator vtable view.
struct Map_140069240{unsigned long long nBuckets;void*ppBuckets;};
void sub_0000000140069240(Map_140069240*); // 0x0000000140069240
struct Header{void*data;unsigned long long count;long long capacity;Map_140069240 map;};
struct Element_1402BD930{unsigned char bytes[312];};
struct Array_1402BD930{Element_1402BD930*pData;long long nSize;
// non-original: explicit shared-word ownership/capacity view models the observed low63-bit clear.
union{long long nCapacity;struct{unsigned long long capacity:63;unsigned long long notOwned:1;};};};
void sub_00000001402BD930(Array_1402BD930*,Element_1402BD930*); // 0x00000001402BD930
struct Object{char pad[1304];Array_1402BD930 array;Header*header;};
__forceinline void Shrink(Array_1402BD930*array){auto cap=static_cast<unsigned long long>(array->nCapacity)&0x7fffffffffffffffull;auto count=static_cast<unsigned long long>(array->nSize);if(count<cap&&array->nCapacity>=0){if(count){auto alloc=sub_0000000140BB4BD0();auto memory=static_cast<Element_1402BD930*>(alloc->pVtbl->Alloc(alloc,count*sizeof(Element_1402BD930),16));sub_00000001402BD930(array,memory);array->pData=memory;array->nCapacity=static_cast<unsigned long long>(array->nSize)&0x7fffffffffffffffull;}else{if(array->nCapacity>=0){auto data=array->pData;auto alloc=sub_0000000140BB4BD0();alloc->pVtbl->Free(alloc,data);}array->pData=nullptr;array->capacity=0;}}}
// 0x00000001402CBD90
void sub_00000001402CBD90(Object* object)
{
    auto header = object->header;
    if (header)
    {
        sub_00000001407D0100();
        sub_0000000140069240(&header->map);
        if (header->capacity >= 0)
        {
            auto data = header->data;
            auto alloc = sub_0000000140BB4BD0();
            alloc->pVtbl->Free(alloc, data);
            header->data = nullptr;
        }
        g_0000000141D0B100.pVtbl->Free(&g_0000000141D0B100, header);
    }
    object->header = nullptr;
    object->array.nSize = 0;
    Shrink(&object->array);
}
