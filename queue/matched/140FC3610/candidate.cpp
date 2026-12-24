#include <cstring>
#include <emmintrin.h>
struct Input_140FC2FD0 {char unknown[8];unsigned int count;};
struct Work_140FC2FD0 {unsigned __int64 first;char unused[8];unsigned __int64 pair[2];unsigned __int64 last; unsigned __int64 unknownTail;};
struct Object_140FC2FD0;
void sub_0000000140FC9DB0(Object_140FC2FD0*,Work_140FC2FD0*); // 0x0000000140FC9DB0
void sub_0000000140FC5E70(Work_140FC2FD0*,Input_140FC2FD0*,Input_140FC2FD0*,Input_140FC2FD0*); // 0x0000000140FC5E70
struct Object_140FC2FD0 {virtual void v0();virtual int Kind();char gap8[0x18];unsigned int count;char gap24[0xC];unsigned int active;char gap34[0xC];unsigned int optional;};
// Runs the two-argument operation on the object when all three buffers have the same size and the object has kind 1 and
// tightly packed rows. The record is 48 bytes in the frame; its last word is not touched here.
// 0x0000000140FC3610
bool sub_0000000140FC3610(Object_140FC2FD0* self,Input_140FC2FD0* a,Input_140FC2FD0* b,Input_140FC2FD0* c){
 if(self->count<2 || a->count!=c->count || !a->count || b->count!=c->count || !b->count || self->Kind()!=1)return false;
 unsigned int active=self->active,optional=self->optional;
 if(self->count!=active)return false;
 if(optional && optional!=active+active)return false;
 Work_140FC2FD0 work;work.first=0;work.last=0;_mm_storeu_si128((__m128i*)work.pair,_mm_setzero_si128());
 sub_0000000140FC9DB0(self,&work);sub_0000000140FC5E70(&work,c,a,b);return true;
}
