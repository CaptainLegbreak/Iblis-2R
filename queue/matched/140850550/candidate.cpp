
// iblis: std:c++17
#include <memory>
#include <utility>
struct Element_140548770{void* pData;long long nSize,nCapacity;char pad_18[0x80];};
struct Array_140534510;
void sub_0000000140534D10(Array_140534510*,Array_140534510*); // 0x0000000140534D10
struct Array_140534510{Element_140548770* pData;long long nCount,nCapacity;Array_140534510(Array_140534510&& other):pData(nullptr),nCount(0),nCapacity(0){sub_0000000140534D10(this,&other);}};
struct Record_140850550{Array_140534510 first,second;Record_140850550(Record_140850550&& other):first(std::move(other.first)),second(std::move(other.second)){} };
// 0x0000000140850550
Record_140850550* sub_0000000140850550(void* pUnused,Record_140850550* pFirst,Record_140850550* pLast,Record_140850550* pOut){return std::uninitialized_move(pFirst,pLast,pOut);}
