#include <cstring>
#include <emmintrin.h>
struct Input_1410475C0 {char unknown[8];unsigned int count;};
struct Work_1410475C0 {unsigned __int64 first;char unused[8];unsigned __int64 pair[2];unsigned __int64 last; unsigned __int64 unknownTail;};
struct Object_1410475C0;
void sub_000000014104E080(Object_1410475C0*,Work_1410475C0*); // 0x000000014104E080
void sub_0000000141049E10(Work_1410475C0*,Input_1410475C0*,Input_1410475C0*); // 0x0000000141049E10
struct Object_1410475C0 {virtual void v0();virtual int Kind();char gap8[0x18];unsigned int count;char gap24[0xC];unsigned int active;char gap34[0xC];unsigned int optional;};
// non-original: inferred compatibility predicate and 48-byte operation record. The extent models the native local frame; final word is untouched and its original identity is unknown, not a recovered class claim.
// 0x00000001410475C0
bool sub_00000001410475C0(Object_1410475C0* self,Input_1410475C0* first,Input_1410475C0* second){
 if(self->count<2 || first->count!=second->count || !first->count || self->Kind()!=1)return false;
 unsigned int active=self->active,optional=self->optional;
 if(self->count!=active)return false;
 if(optional && optional!=active+active)return false;
 Work_1410475C0 work;work.first=0;work.last=0;_mm_storeu_si128((__m128i*)work.pair,_mm_setzero_si128());
 sub_000000014104E080(self,&work);sub_0000000141049E10(&work,second,first);return true;
}




