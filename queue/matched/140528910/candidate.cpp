#include <intrin.h>
struct Ref{virtual void S0();virtual void S1();virtual void Destroy();virtual void DeleteThis();long volatile uses,weaks;};
struct Element_140528C10;
void sub_0000000140528C10(Element_140528C10*,Element_140528C10*); // 0x0000000140528C10
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Record{char* data;unsigned long long size;long long cap;char gap18[0x308];Ref* ref;};
// Inferred 328-byte record, actual192-byte nested elements and weak control ownership.
// 0x0000000140528910
void sub_0000000140528910(Record*first,Record*last){for(;first!=last;++first){auto ref=first->ref;if(ref&&_InterlockedExchangeAdd(&ref->weaks,-1)==1)ref->DeleteThis();sub_0000000140528C10(reinterpret_cast<Element_140528C10*>(first->data),reinterpret_cast<Element_140528C10*>(first->data+first->size*192));if(first->cap>=0){auto memory=first->data;sub_0000000140B3AC60()->Free(memory);first->data=nullptr;}}}

