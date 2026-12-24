#include <algorithm>
#include <new>
// Non-original generic int-array range resize view, using real assignment and value-copy construction algorithms.
struct Range{int* first;int* last;int* end;};
struct Array_140207D40{int* pData;unsigned long long nCount;};
struct IntArray_14020B9D0{int* pData;unsigned long long nCount;Range Insert(int*,unsigned long long); // 0x0000000140210350
// iblis: differs non-original minimal container view
};
int* sub_0000000140207D40(Array_140207D40*,int*,int*); // 0x0000000140207D40
// 0x0000000140275110
void sub_0000000140275110(IntArray_14020B9D0* array,unsigned long long count,const int& value){auto old=array->nCount;if(count<old){sub_0000000140207D40((Array_140207D40*)array,array->pData+count,array->pData+old);}else if(count>old){auto range=array->Insert(array->pData+old,count-old);auto middle=range.last;auto first=range.first;for(auto remaining=middle-first;remaining>0;--remaining){new(first)int(value);++first;}auto end=range.end;for(auto at=middle;at!=end;)*at++=value;}}
