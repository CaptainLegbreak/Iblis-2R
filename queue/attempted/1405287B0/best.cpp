#include <cstring>
#include <algorithm>
#include <memory>
struct Range{int*first;int*last;int*end;};
struct Array_14024D090{int*pData;unsigned long long nCount;Range Insert(int*,unsigned long long); // 0x0000000140256C20
};
// Non-original generic range insertion wrapper, preserving real constructed/unconstructed spans.
// 0x00000001405287B0
int* sub_00000001405287B0(Array_14024D090*self,int*position,const int*first,const int*last){auto index=position-self->pData;auto range=self->Insert(position,last-first);auto begin=range.first;auto count=(unsigned long long)(range.last-begin);for(;count;--count){new(begin++)int(*first++);}auto remaining=(unsigned long long)(last-first);memcpy(range.last,first,remaining*sizeof(int));return self->pData+index;}





