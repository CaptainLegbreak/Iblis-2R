struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x140B3AC60
struct Element_0000000140C3DFE0{char data[488];};
void sub_0000000140C3DFE0(Element_0000000140C3DFE0*,Element_0000000140C3DFE0*); // 0x140C3DFE0
void sub_0000000140C985F0(Element_0000000140C3DFE0*,Element_0000000140C3DFE0*); // 0x140C985F0
struct Array_140C988F0{Element_0000000140C3DFE0*data;unsigned long long count;long long capacity;};
// non-original: inferred488B element relocation and array ownership interface.
// 0x140C988F0
void sub_0000000140C988F0(Array_140C988F0*a,Element_0000000140C3DFE0*out){auto first=a->data;auto last=first+a->count;for(;first!=last;++out,++first)sub_0000000140C985F0(out,first);sub_0000000140C3DFE0(a->data,a->data+a->count);if(a->capacity>=0){auto memory=a->data;sub_0000000140B3AC60()->Free(memory);a->data=0;}}

