#include <algorithm>
#include <iterator>
#include <new>
#include <cstdint>

// non-original: an argument that goes through a small class with a copy constructor of its own. The call's order of work follows from it.
template<class T> struct ArgClass_14041EDD0
{
    T value;
    __forceinline ArgClass_14041EDD0(const ArgClass_14041EDD0& tOther) : value(tOther.value) {}
};
template<class T> __forceinline T CopyArg_14041EDD0(const T& value) { return ArgClass_14041EDD0<T>((const ArgClass_14041EDD0<T>&)value).value; }
struct Element_140150620 {unsigned long long a,b;};
struct Array_140150620;
void sub_0000000140150620(Array_140150620*,unsigned long long); // 0x0000000140150620
// iblis: differs copied actual submitted150620 reserve definition; older Buffer/int declaration does not describe its full64-bit capacity ABI.
struct Array_140150620 {using value_type=Element_140150620;value_type* pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;
 value_type& operator[](unsigned long long index){return pData[index];}
 void push_back(const value_type& value){
 // non-original integer address difference retains native signed SAR alias-index behavior without subtracting unrelated C++ pointers.
 auto index=static_cast<unsigned long long>((reinterpret_cast<std::intptr_t>(&value)-reinterpret_cast<std::intptr_t>(pData))>>4);
 if(nCount==nCapacity)sub_0000000140150620(this,nCapacity+1);
 if(index<nCount)new(&(*this)[nCount])value_type(CopyArg_14041EDD0((*this)[index]));else new(&(*this)[nCount])value_type(value);++nCount;
 }};
std::back_insert_iterator<Array_140150620> sub_000000014041EED0(const Element_140150620*,const Element_140150620*,std::back_insert_iterator<Array_140150620>); // 0x000000014041EED0
// 0x000000014041EDD0
std::back_insert_iterator<Array_140150620> sub_000000014041EDD0(const Element_140150620*first,const Element_140150620*end,const Element_140150620*second,const Element_140150620*secondEnd,std::back_insert_iterator<Array_140150620>out){while(first!=end){if(second==secondEnd)break;unsigned a=unsigned(first->a),b=unsigned(second->a);if(a<b){*out++=*first;++first;}else{++second;if(!(b<a))++first;}}out=sub_000000014041EED0(first,end,out);return out;}
