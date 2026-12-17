#include "D2Assert.h"
extern int g_dwBitMasks[]; // 0x000000014165ABB0
struct Object_1404212F0{char unknown[0x11];unsigned char first;char gap12[2];unsigned char second;char gap15[0x2F0-0x15];int quest;};
struct BitBuffer_1404212F0{unsigned char* data;};
inline bool Bit_1404212F0(const unsigned char* data,long long bit){auto byte=*(const volatile unsigned char*)(data+(bit>>3));return (byte & (unsigned char)g_dwBitMasks[bit&7])!=0;}
// non-original: explicit qualified state reads preserve native fresh query sequence; aligned quest base bit is directly masked1, no original qualifier claim.
// 0x00000001404212F0
bool sub_00000001404212F0(Object_1404212F0* self,unsigned short code,int,BitBuffer_1404212F0* buffer){
 if(code!=0x94)return false;
 int quest=self->quest;
 D2_ASSERT(buffer);
 auto data=buffer->data;long long base=(int)((unsigned int)quest<<4);
 if(data[base>>3]&1)return false;
 if((self->first==1&&self->second==1&&!Bit_1404212F0(data,base+1))||Bit_1404212F0(data,base+1))return true;
 return false;
}


