
// iblis: std:c++17
#include <memory>
#include <utility>
struct Element_1405B7240{void* pData;long long nSize,nCapacity;char pad_18[0x80];};
struct Array_1405A2E40;
void sub_00000001405A3640(Array_1405A2E40*,Array_1405A2E40*); // 0x00000001405A3640
struct Array_1405A2E40{Element_1405B7240* pData;long long nCount,nCapacity;Array_1405A2E40(Array_1405A2E40&& other):pData(nullptr),nCount(0),nCapacity(0){sub_00000001405A3640(this,&other);}};
struct Record_1408C1A50{Array_1405A2E40 first,second;Record_1408C1A50(Record_1408C1A50&& other):first(std::move(other.first)),second(std::move(other.second)){} };
// 0x00000001408C1A50
Record_1408C1A50* sub_00000001408C1A50(void* pUnused,Record_1408C1A50* pFirst,Record_1408C1A50* pLast,Record_1408C1A50* pOut){return std::uninitialized_move(pFirst,pLast,pOut);}
