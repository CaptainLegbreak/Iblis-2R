// non-original: integer address views and a compiler barrier retain observed alias arithmetic and the statement boundary before the epilogue.
#include <intrin.h>
struct ByteArray_00000001400E81B0{unsigned char*pData;unsigned long long nCount;long long nCapacity;};
struct Array_1400E8220{char*pData;unsigned long long nCount;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;char&operator[](unsigned long long i){return pData[i];}};
void* sub_00000001400E8220(Array_1400E8220*,unsigned long long); // 0x00000001400E8220
void sub_00000001400E81B0(ByteArray_00000001400E81B0*,unsigned char*); // 0x00000001400E81B0
// 0x00000001400E8CF0
void sub_00000001400E8CF0(Array_1400E8220*a,const char&value){auto data=a->pData;long long index=reinterpret_cast<long long>(&value)-reinterpret_cast<long long>(data);auto capacity=a->nCapacity;auto count=a->nCount;if(count==capacity){auto requested=capacity+1;if(requested>capacity){data=static_cast<char*>(sub_00000001400E8220(a,requested));sub_00000001400E81B0(reinterpret_cast<ByteArray_00000001400E81B0*>(a),reinterpret_cast<unsigned char*>(data));a->bNotOwned=0;count=a->nCount;a->pData=data;}}auto dest=&(*a)[count];auto source=static_cast<unsigned long long>(index)<count?&(*a)[index]:&value;*dest=*source;++a->nCount;_ReadWriteBarrier();}
