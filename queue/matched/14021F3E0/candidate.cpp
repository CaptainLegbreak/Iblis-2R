
#include <string.h>
struct Grow_0000000140221040{unsigned short* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bExternal:1;};
void sub_0000000140221040(Grow_0000000140221040*,unsigned long long); // 0x0000000140221040
// non-original: reconstructed generic erase/zero-construction helpers pending the actual container type.
inline void Erase_14021F3E0(Grow_0000000140221040* self,unsigned short* first,unsigned short* last){if(first!=last){auto end=self->pData+self->nSize;auto count=end-last;memcpy(first,last,count*sizeof(unsigned short));self->nSize=first+count-self->pData;}}
inline void Construct_14021F3E0(unsigned short* first,unsigned short* last){memset(first,0,(last-first)*sizeof(unsigned short));}
// 0x000000014021F3E0
void sub_000000014021F3E0(Grow_0000000140221040* self,unsigned long long size){if(size<self->nSize)Erase_14021F3E0(self,self->pData+size,self->pData+self->nSize);else if(size>self->nSize){sub_0000000140221040(self,size);Construct_14021F3E0(self->pData+self->nSize,self->pData+size);self->nSize=size;}}
