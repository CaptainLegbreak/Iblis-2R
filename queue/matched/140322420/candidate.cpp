// non-original: integer address views and a compiler barrier retain observed alias arithmetic and the statement boundary before the epilogue.
#include <intrin.h>
struct ByteArray_00000001402206E0{unsigned char*pData;unsigned long long nCount;long long nCapacity;};
struct GrowArray_1400D6190{int*pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;int&operator[](unsigned long long i){return pData[i];}};
void* sub_00000001400D6190(GrowArray_1400D6190*,unsigned long long); // 0x00000001400D6190
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001402206E0(ByteArray_00000001402206E0*,unsigned char*); // 0x00000001402206E0
// iblis: differs this unit's own view of the types; same registers and sizes
// 0x0000000140322420
void sub_0000000140322420(GrowArray_1400D6190*a,const int&value){auto data=a->pData;long long index=&value-data;auto capacity=a->nCapacity;auto count=a->nCount;if(count==capacity){auto requested=capacity+1;if(requested>capacity){data=static_cast<int*>(sub_00000001400D6190(a,requested));sub_00000001402206E0(reinterpret_cast<ByteArray_00000001402206E0*>(a),reinterpret_cast<unsigned char*>(data));a->bNotOwned=0;count=a->nCount;a->pData=data;}}auto dest=&(*a)[count];auto source=static_cast<unsigned long long>(index)<count?&(*a)[index]:&value;*dest=*source;++a->nCount;_ReadWriteBarrier();}
