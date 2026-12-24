#include <algorithm>
#include <iterator>
#include <new>
#include <cstdint>
struct Element_1401254E0 {unsigned long long a,b;};
struct Array_1401254E0;
void sub_00000001401254E0(Array_1401254E0*,unsigned long long); // 0x00000001401254E0
// iblis: differs copied actual submitted150620 reserve definition; older Buffer/int declaration does not describe its full64-bit capacity ABI.
struct Array_1401254E0 {using value_type=Element_1401254E0;value_type* pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;
 value_type& operator[](unsigned long long index){return pData[index];}
 void push_back(const value_type& value){
 // non-original integer address difference retains native signed SAR alias-index behavior without subtracting unrelated C++ pointers.
 auto index=static_cast<unsigned long long>((reinterpret_cast<std::intptr_t>(&value)-reinterpret_cast<std::intptr_t>(pData))>>4);
 if(nCount==nCapacity)sub_00000001401254E0(this,nCapacity+1);
 if(index<nCount)new(&(*this)[nCount])value_type((*this)[index]);else new(&(*this)[nCount])value_type(value);++nCount;
 }};
// 0x00000001403C6900
std::back_insert_iterator<Array_1401254E0> sub_00000001403C6900(const Element_1401254E0* first,const Element_1401254E0* end,std::back_insert_iterator<Array_1401254E0> out){return std::copy(first,end,out);}
