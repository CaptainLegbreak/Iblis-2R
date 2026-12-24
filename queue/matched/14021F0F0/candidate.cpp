#include <cstring>
struct IntArray_00000001402206E0 {int* pData;unsigned long long nCount;long long nCapacity;};
void* sub_00000001400D6190(IntArray_00000001402206E0*,unsigned long long); // 0x00000001400D6190
// iblis: differs equivalent24-byte scalar-int array view of canonical GrowArray allocation helper.
void sub_00000001402206E0(IntArray_00000001402206E0*,int*); // 0x00000001402206E0
inline void Erase(IntArray_00000001402206E0* self,int* first,int* last) {
 if(first!=last){auto end=self->pData+self->nCount;auto count=end-last;std::memcpy(first,last,count*sizeof(int));auto result=first+count;self->nCount=result-self->pData;}
}
// 0x000000014021F0F0
void sub_000000014021F0F0(IntArray_00000001402206E0* self,unsigned long long count) {
 if(count<self->nCount)Erase(self,self->pData+count,self->pData+self->nCount);
 else if(count>self->nCount) {
  if(count>(static_cast<unsigned long long>(self->nCapacity)&0x7fffffffffffffffull)) {
   auto data=static_cast<int*>(sub_00000001400D6190(self,count));
   sub_00000001402206E0(self,data);
   self->nCapacity&=0x7fffffffffffffffull;self->pData=data;
  }
  auto first=self->pData+self->nCount;auto last=self->pData+count;
  std::memset(first,0,(last-first)*sizeof(int));self->nCount=count;
 }
}
