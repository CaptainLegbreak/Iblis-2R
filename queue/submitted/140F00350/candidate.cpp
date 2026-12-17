#include <cstring>
struct Array_1407E61B0{void* pData;unsigned nSize,nCapacity;Array_1407E61B0& operator=(const Array_1407E61B0&);};
bool sub_00000001407E61B0(Array_1407E61B0*,unsigned); // 0x00000001407E61B0
inline Array_1407E61B0& Array_1407E61B0::operator=(const Array_1407E61B0& source){if(&source!=this){auto destination=pData;auto data=source.pData;auto size=source.nSize;if(data!=destination){nSize=0;if(data&&size){if(size>nCapacity){if(!sub_00000001407E61B0(this,size))return *this;destination=pData;}nSize=size;std::memcpy(destination,data,static_cast<unsigned long long>(nSize)*8);}}}return *this;}
struct Owner{unsigned long long word;Array_1407E61B0 array;};
extern Owner g_0000000141EBB100; // 0x0000000141EBB100
// Inferred assignment from global defaults, canonical8B element array copy; whole global aggregate view includes adjacent data/count fields at+8/+10.
// 0x0000000140F00350
Owner* sub_0000000140F00350(Owner* self){self->word=g_0000000141EBB100.word;self->array=g_0000000141EBB100.array;return self;}

