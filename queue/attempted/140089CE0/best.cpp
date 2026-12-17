#include <intrin.h>
#include <algorithm>
#include <string.h>
// Non-original intrinsic selection: preserve the observed real CRT call even for an empty tail.
#pragma function(memcpy)
struct Map_1400893F0;
Map_1400893F0* sub_00000001400891E0(); // 0x00000001400891E0
// Non-original observed16-byte registry/array prefix; compiler-sequenced predicate preserves the observed first count read before the normal range-count read. Canonical getter remains opaque.
struct Entry_89CE0{unsigned int key;void* callback;};
struct Registry_89CE0{char prefix[0x28];Entry_89CE0* data;unsigned long long count,capacity;};
// Non-original wrapping arithmetic boundaries preserve the observed modulo-address subtraction and addition.
inline unsigned long long Sub_89CE0(unsigned long long a,unsigned long long b){unsigned long long value;_subborrow_u64(0,a,b,&value);return value;}
inline unsigned long long Add_89CE0(unsigned long long a,unsigned long long b){unsigned long long value;_addcarry_u64(0,a,b,&value);return value;}
// Non-original affine byte-count view is equivalent to end-minus-last for this16-byte array and preserves the observed tail-copy boundary.
inline void Erase_89CE0(Registry_89CE0* p,Entry_89CE0* first,Entry_89CE0* last){if(first!=last){unsigned long long bytes=p->count*sizeof(Entry_89CE0);bytes=Sub_89CE0(bytes,(unsigned long long)last);bytes=Add_89CE0(bytes,(unsigned long long)p->data);bytes&=~15ull;memcpy(first,last,bytes);p->count=(long long)(bytes-(unsigned long long)p->data+(unsigned long long)first)>>4;}}
// Non-original equivalent classic remove-if boundary separates the first search iterator from the subsequent write iterator.
inline Entry_89CE0* Remove_89CE0(Entry_89CE0* begin,Entry_89CE0* end,unsigned int key,void* callback){Entry_89CE0* it=begin;for(;it!=end;++it){if(it->key==key&&it->callback==callback){Entry_89CE0* out=it;for(++it;it!=end;++it){if(!(it->key==key&&it->callback==callback)){*out=*it;++out;}}return out;}}return it;}
// Removes registry entries matching both key and callback.
// 0x0000000140089CE0
void sub_0000000140089CE0(unsigned int key,void* callback){auto p=(Registry_89CE0*)sub_00000001400891E0();if(p->count){_ReadWriteBarrier();Entry_89CE0* begin=p->data;Entry_89CE0* end=begin+p->count;Entry_89CE0* first=Remove_89CE0(begin,end,key,callback);Erase_89CE0(p,first,p->count+p->data);}}










