#include <cstring>
using Element_140206DA0=unsigned;
struct Array_140206DA0 {Element_140206DA0* pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
void sub_000000014009C760(Array_140206DA0*,unsigned long long); // 0x000000014009C760
// iblis: differs scalarDWORD view of the same24-byte array ABI; verified reserve uses an equivalent one-unsigned-member element wrapper.
inline void Erase(Array_140206DA0* self,Element_140206DA0* first,Element_140206DA0* last) {
 if(first!=last) {
  auto end=self->pData+self->nCount;
  auto count=end-last;
  std::memcpy(first,last,count*sizeof(Element_140206DA0));
  auto result=first+count;
  self->nCount=result-self->pData;
 }
}
// 0x0000000140206DA0
void sub_0000000140206DA0(Array_140206DA0* self,unsigned long long count) {
 if(count<self->nCount)Erase(self,self->pData+count,self->pData+self->nCount);
 else if(count>self->nCount) {
  sub_000000014009C760(self,count);
  auto first=self->pData+self->nCount;
  auto last=self->pData+count;
  std::memset(first,0,(last-first)*sizeof(Element_140206DA0));
  self->nCount=count;
 }
}
