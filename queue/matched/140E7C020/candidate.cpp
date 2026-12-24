#include <cstring>
struct Array_140775090{void* pData;unsigned nSize,nCapacity;Array_140775090& operator=(const Array_140775090&);};
bool sub_0000000140775090(Array_140775090*,unsigned); // 0x0000000140775090
inline Array_140775090& Array_140775090::operator=(const Array_140775090& source){if(&source!=this){auto destination=pData;auto data=source.pData;auto size=source.nSize;if(data!=destination){nSize=0;if(data&&size){if(size>nCapacity){if(!sub_0000000140775090(this,size))return *this;destination=pData;}nSize=size;std::memcpy(destination,data,static_cast<unsigned long long>(nSize)*8);}}}return *this;}
struct Owner{unsigned long long word;Array_140775090 array;};
extern Owner g_0000000141DCBD30; // 0x0000000141DCBD30
// Inferred assignment from global defaults, canonical8B element array copy; whole global aggregate view includes adjacent data/count fields at+8/+10.
// 0x0000000140E7C020
Owner* sub_0000000140E7C020(Owner* self){self->word=g_0000000141DCBD30.word;self->array=g_0000000141DCBD30.array;return self;}

