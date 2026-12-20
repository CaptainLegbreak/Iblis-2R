#include <algorithm>
#include <new>
// Non-original generic int-array range resize view, using real assignment and value-copy construction algorithms.
struct Range{int* first;int* last;int* end;};
struct Array_14024D090{int* pData;unsigned long long nCount;};
struct IntArray_140250D70{int* pData;unsigned long long nCount;Range Insert(int*,unsigned long long); // 0x0000000140256C20
// iblis: differs non-original minimal container view
};
int* sub_000000014024D090(Array_14024D090*,int*,int*); // 0x000000014024D090
// 0x00000001402BD120
void sub_00000001402BD120(IntArray_140250D70* array,unsigned long long count,const int& value){auto old=array->nCount;if(count<old){sub_000000014024D090((Array_14024D090*)array,array->pData+count,array->pData+old);}else if(count>old){auto range=array->Insert(array->pData+old,count-old);auto middle=range.last;auto first=range.first;for(auto remaining=middle-first;remaining>0;--remaining){new(first)int(value);++first;}auto end=range.end;for(auto at=middle;at!=end;)*at++=value;}}
