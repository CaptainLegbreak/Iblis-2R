// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Object_140087380{
char prefix[0x70];
Object_140087380::~Object_140087380(); // 0x0000000140087380
// Fixed-MSVC in-class qualification spells the canonical destructor marker; the zero-argument ABI is unchanged.
};struct Owner_1402C8210{
char prefix[0x1e0];
Owner_1402C8210::~Owner_1402C8210(); // 0x00000001402C8210
// Fixed-MSVC in-class qualification spells the canonical destructor marker; the zero-argument ABI is unchanged.
};struct Array_1402C46B0{void*data;unsigned long long size;long long capacity;};void sub_00000001402C46B0(Array_1402C46B0*); // 0x00000001402C46B0
struct Nested{Array_1402C46B0 array;__forceinline ~Nested(){sub_00000001402C46B0(&array);}};struct Small{unsigned long long opaque;Nested nested;};struct Large{Object_140087380 prefix;char tail[0x700];};
template<class T>struct Array{T*data;unsigned long long size;long long capacity;__forceinline ~Array(){for(auto p=data,end=p+size;p!=end;++p)p->~T();if(capacity>=0){auto old=data;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);data=nullptr;}}};
struct RawBuffer{void*data;unsigned long long size;long long capacity;__forceinline ~RawBuffer(){if(capacity>=0){auto old=data;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,old);data=nullptr;}}};
// Reconstructed initialized-prefix member layout: opaque class prefixes retain the verified external destructor ABIs; it does not claim the unseen complete source hierarchy.
struct Record{char prefix[0x28];Owner_1402C8210 base;RawBuffer raw;Nested nested;Array<Small>small;Array<Large>large;__forceinline ~Record(){}};
static_assert(sizeof(Record)==0x268,"record stride");static_assert(sizeof(Large)==0x770,"large stride");
// 0x00000001402C7ED0
void sub_00000001402C7ED0(Record*first,Record*end){for(;first!=end;++first)first->~Record();}
