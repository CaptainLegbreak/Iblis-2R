#include <cstring>
using Element_14024C0F0=unsigned;
struct Array_14024C0F0 {Element_14024C0F0* pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
void sub_00000001400AD4E0(Array_14024C0F0*,unsigned long long); // 0x00000001400AD4E0
// iblis: differs scalarDWORD view of the same24-byte array ABI; verified reserve uses an equivalent one-unsigned-member element wrapper.
inline void Erase(Array_14024C0F0* self,Element_14024C0F0* first,Element_14024C0F0* last) {
 if(first!=last) {
  auto end=self->pData+self->nCount;
  auto count=end-last;
  std::memcpy(first,last,count*sizeof(Element_14024C0F0));
  auto result=first+count;
  self->nCount=result-self->pData;
 }
}
// 0x000000014024C0F0
void sub_000000014024C0F0(Array_14024C0F0* self,unsigned long long count) {
 if(count<self->nCount)Erase(self,self->pData+count,self->pData+self->nCount);
 else if(count>self->nCount) {
  sub_00000001400AD4E0(self,count);
  auto first=self->pData+self->nCount;
  auto last=self->pData+count;
  std::memset(first,0,(last-first)*sizeof(Element_14024C0F0));
  self->nCount=count;
 }
}
