// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Object_140078550{
char prefix[0x70];
Object_140078550::~Object_140078550(); // 0x0000000140078550
// Fixed-MSVC in-class qualification spells the canonical destructor marker; the zero-argument ABI is unchanged.
};struct Owner_14027ED70{
char prefix[0x210];
Owner_14027ED70::~Owner_14027ED70(); // 0x000000014027ED70
// Fixed-MSVC in-class qualification spells the canonical destructor marker; the zero-argument ABI is unchanged.
};struct Array_14027B5C0{void*data;unsigned long long size;long long capacity;};
void sub_000000014027B5C0(Array_14027B5C0*); // 0x000000014027B5C0
struct Nested{Array_14027B5C0 array;__forceinline ~Nested(){sub_000000014027B5C0(&array);}};struct Small{unsigned long long opaque;Nested nested;};struct Large{Object_140078550 prefix;char tail[0x688];};
template<class T>struct Array{T*data;unsigned long long size;long long capacity;__forceinline ~Array(){for(auto p=data,end=p+size;p!=end;++p)p->~T();if(capacity>=0){auto old=data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,old);data=nullptr;}}};
struct RawBuffer{void*data;unsigned long long size;long long capacity;__forceinline ~RawBuffer(){if(capacity>=0){auto old=data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,old);data=nullptr;}}};
// Reconstructed initialized-prefix member layout: opaque class prefixes retain the verified external destructor ABIs; it does not claim the unseen complete source hierarchy.
struct Record{char prefix[0x28];Owner_14027ED70 base;RawBuffer raw;Nested nested;Array<Small>small;Array<Large>large;__forceinline ~Record(){}};
static_assert(sizeof(Record)==0x298,"record stride");static_assert(sizeof(Large)==0x6F8,"large stride");
// 0x000000014027EA60
void sub_000000014027EA60(Record*first,Record*end){for(;first!=end;++first)first->~Record();}
