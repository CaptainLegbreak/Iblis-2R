struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
struct Element_0000000140CB9220{char data[488];};
void sub_0000000140CB9220(Element_0000000140CB9220*,Element_0000000140CB9220*); // 0x140CB9220
void sub_0000000140D1B2C0(Element_0000000140CB9220*,Element_0000000140CB9220*); // 0x140D1B2C0
struct Array_140D1B5C0{Element_0000000140CB9220*data;unsigned long long count;long long capacity;};
// non-original: inferred488B element relocation and array ownership interface.
// 0x140D1B5C0
void sub_0000000140D1B5C0(Array_140D1B5C0*a,Element_0000000140CB9220*out){auto first=a->data;auto last=first+a->count;for(;first!=last;++out,++first)sub_0000000140D1B2C0(out,first);sub_0000000140CB9220(a->data,a->data+a->count);if(a->capacity>=0){auto memory=a->data;sub_0000000140BB4BD0()->Free(memory);a->data=0;}}

