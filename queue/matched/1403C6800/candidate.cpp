#include <algorithm>
#include <iterator>
#include <new>
#include <cstdint>

// non-original: an argument that goes through a small class with a copy constructor of its own. The call's order of work follows from it.
template<class T> struct ArgClass_1403C6800
{
    T value;
    __forceinline ArgClass_1403C6800(const ArgClass_1403C6800& tOther) : value(tOther.value) {}
};
template<class T> __forceinline T CopyArg_1403C6800(const T& value) { return ArgClass_1403C6800<T>((const ArgClass_1403C6800<T>&)value).value; }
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
 if(index<nCount)new(&(*this)[nCount])value_type(CopyArg_1403C6800((*this)[index]));else new(&(*this)[nCount])value_type(value);++nCount;
 }};
std::back_insert_iterator<Array_1401254E0> sub_00000001403C6900(const Element_1401254E0*,const Element_1401254E0*,std::back_insert_iterator<Array_1401254E0>); // 0x00000001403C6900
// 0x00000001403C6800
std::back_insert_iterator<Array_1401254E0> sub_00000001403C6800(const Element_1401254E0*first,const Element_1401254E0*end,const Element_1401254E0*second,const Element_1401254E0*secondEnd,std::back_insert_iterator<Array_1401254E0>out){while(first!=end){if(second==secondEnd)break;unsigned a=unsigned(first->a),b=unsigned(second->a);if(a<b){*out++=*first;++first;}else{++second;if(!(b<a))++first;}}out=sub_00000001403C6900(first,end,out);return out;}
