// non-original: integer address views and a compiler barrier retain observed alias arithmetic and the statement boundary before the epilogue.
#include <intrin.h>
struct ByteArray_0000000140104860{unsigned char*pData;unsigned long long nCount;long long nCapacity;};
struct Array_1401048D0{char*pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;char&operator[](unsigned long long i){return pData[i];}};
void* sub_00000001401048D0(Array_1401048D0*,unsigned long long); // 0x00000001401048D0
void sub_0000000140104860(ByteArray_0000000140104860*,unsigned char*); // 0x0000000140104860
// 0x00000001401053A0
void sub_00000001401053A0(Array_1401048D0*a,const char&value){auto data=a->pData;long long index=reinterpret_cast<long long>(&value)-reinterpret_cast<long long>(data);auto capacity=a->nCapacity;auto count=a->nCount;if(count==capacity){auto requested=capacity+1;if(requested>capacity){data=static_cast<char*>(sub_00000001401048D0(a,requested));sub_0000000140104860(reinterpret_cast<ByteArray_0000000140104860*>(a),reinterpret_cast<unsigned char*>(data));a->bNotOwned=0;count=a->nCount;a->pData=data;}}auto dest=&(*a)[count];auto source=static_cast<unsigned long long>(index)<count?&(*a)[index]:&value;*dest=*source;++a->nCount;_ReadWriteBarrier();}
