#include <algorithm>
#include "D2Assert.h"
#include <cstring>
struct Object{char pad[0x68];void**data;unsigned long long count;};
inline void Erase(Object*self,void**found,void**end){D2_ASSERT(found!=self->data+self->count);std::memcpy(found,found+1,(end-(found+1))*sizeof(void*));--self->count;}
// 0x00000001401F7CC0
void sub_00000001401F7CC0(Object*self,void*value){D2_ASSERT(self);D2_ASSERT(value);auto begin=self->data;auto end=begin+self->count;D2_ASSERT(std::all_of(begin,end,[](void*p){return p!=nullptr;}));auto found=std::find(begin,end,value);Erase(self,found,end);}
