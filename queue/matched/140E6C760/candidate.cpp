
#include <new>
using Size=unsigned long long;
struct Entry_140779200{int first,second,third;Entry_140779200():second(-1),third(0){}};
struct TripleArray_140779200{Entry_140779200*pData;unsigned size,nCount;Entry_140779200&Back(){return pData[size-1];}};
bool sub_0000000140779200(TripleArray_140779200*,unsigned); // 0x0000000140779200
struct Pair_EF0A90{int first,second;};
struct Source_EF0A90{char prefix[0x10];Pair_EF0A90*pairs;unsigned size,capacity;Pair_EF0A90*values;unsigned valueCount;};
struct Self_EF0A90{unsigned generation;char gap4[0xc];TripleArray_140779200 array;char gap20[0x10];Size handle,value;};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
static inline bool Append_EF0A90(TripleArray_140779200*a){struct { unsigned v; } next = { a->size+1 };unsigned old=a->size;if(old>=a->nCount){unsigned grown;if(!next.v)grown=8;else{grown=next.v+8+(next.v>>1);if(grown<next.v)return false;}if(!sub_0000000140779200(a,grown))return false;}auto slot=reinterpret_cast<Entry_140779200*>(reinterpret_cast<Size>(a->pData)+Size(old)*sizeof(Entry_140779200));a->size=next.v;if(slot)new(slot)Entry_140779200;return true;}
// non-original observed value/array layout; flat-address slot formation preserves the actual nullable constructor destination without null-pointer arithmetic. Actual default element fields are second=-1/third=0; first remains unwritten until its real assignment.
// 0x0000000140E6C760
bool sub_0000000140E6C760(Self_EF0A90*self,const Size*value,Size handle,Source_EF0A90*source){self->handle=handle;self->value=*value;unsigned limit=source->valueCount;auto array=&self->array;if(limit>array->nCount && !sub_0000000140779200(array,limit))return false;auto first=source->pairs;auto last=first+source->size;for(;first!=last;++first){if(first->first>=100){unsigned index=static_cast<unsigned>(first->first)-100;if(index<limit){Append_EF0A90(array);array->Back().second=first->second;array->Back().first=source->values[index].second;array->Back().third=source->values[index].first;}}}return self->generation!=(*(unsigned*)&g_0000000141C48F60);}
