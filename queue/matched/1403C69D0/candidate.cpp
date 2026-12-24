#include <algorithm>
#include <iterator>
#include <new>
#include <cstdint>
struct Record{unsigned data[4];int flag;};struct Array;
void sub_00000001403C6AE0(Array*,unsigned long long); // 0x00000001403C6AE0
struct Array{using value_type=Record;Record*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;Record&operator[](unsigned long long i){return data[i];}void push_back(const Record&value){
// Non-original integer displacement model avoids subtracting unrelated pointers while retaining observed alias index division.
auto index=static_cast<unsigned long long>((reinterpret_cast<std::intptr_t>(&value)-reinterpret_cast<std::intptr_t>(data))/static_cast<std::intptr_t>(sizeof(Record)));if(size==capacity)sub_00000001403C6AE0(this,capacity+1);if(index<size)new(&(*this)[size])Record((*this)[index]);else new(&(*this)[size])Record(value);++size;}};
// 0x00000001403C69D0
std::back_insert_iterator<Array> sub_00000001403C69D0(const Record*first,const Record*end,std::back_insert_iterator<Array>out){return std::copy_if(first,end,out,[](const Record&r){return r.flag==-1;});}
