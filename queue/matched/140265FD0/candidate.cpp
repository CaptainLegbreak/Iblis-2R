#include <cstring>
struct IntArray_00000001402675C0 {int* pData;unsigned long long nCount;long long nCapacity;};
void* sub_00000001400EDA80(IntArray_00000001402675C0*,unsigned long long); // 0x00000001400EDA80
// iblis: differs equivalent24-byte scalar-int array view of canonical GrowArray allocation helper.
void sub_00000001402675C0(IntArray_00000001402675C0*,int*); // 0x00000001402675C0
inline void Erase(IntArray_00000001402675C0* self,int* first,int* last) {
 if(first!=last){auto end=self->pData+self->nCount;auto count=end-last;std::memcpy(first,last,count*sizeof(int));auto result=first+count;self->nCount=result-self->pData;}
}
// 0x0000000140265FD0
void sub_0000000140265FD0(IntArray_00000001402675C0* self,unsigned long long count) {
 if(count<self->nCount)Erase(self,self->pData+count,self->pData+self->nCount);
 else if(count>self->nCount) {
  if(count>(static_cast<unsigned long long>(self->nCapacity)&0x7fffffffffffffffull)) {
   auto data=static_cast<int*>(sub_00000001400EDA80(self,count));
   sub_00000001402675C0(self,data);
   self->nCapacity&=0x7fffffffffffffffull;self->pData=data;
  }
  auto first=self->pData+self->nCount;auto last=self->pData+count;
  std::memset(first,0,(last-first)*sizeof(int));self->nCount=count;
 }
}
