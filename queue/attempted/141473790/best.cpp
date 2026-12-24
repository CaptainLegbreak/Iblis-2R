#include <string.h>
struct View_1501DD0{const char*data;unsigned long long size;};
struct Record_1501DD0{View_1501DD0 first;char pad10[0x18];View_1501DD0 second;};
inline int Compare_1501DD0(const View_1501DD0&a,const View_1501DD0&b){auto size=a.size<b.size?a.size:b.size;int result=0;if(size)result=memcmp(a.data,b.data,size);if(!result)result=(int)((unsigned int)a.size-(unsigned int)b.size);return result;}
// Non-original explicit low32 length snapshot models the observed result-width boundary for the reverse comparison.
inline int Reverse_1501DD0(const View_1501DD0&a,const View_1501DD0&b,int aSize){auto size=a.size<b.size?a.size:b.size;int result=0;if(size)result=memcmp(a.data,b.data,size);if(!result)result=(int)((unsigned int)aSize-(unsigned int)b.size);return result;}
// Non-original inferred comparison functor ABI; firstRCX is observed unused comparator object, records are RDX/R8.
// 0x0000000141473790
bool sub_0000000141473790(void*comparator,const Record_1501DD0*a,const Record_1501DD0*b){if(Compare_1501DD0(a->first,b->first)<0)return true;int snapshot=(int)b->first.size;if(Reverse_1501DD0(b->first,a->first,snapshot)<0)return false;return Compare_1501DD0(a->second,b->second)<0;}
